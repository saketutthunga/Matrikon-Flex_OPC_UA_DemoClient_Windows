/* -----------------------------------------------------------------------------------------------------------------
                                        COPYRIGHT (c) 2009 - 2017
                                         HONEYWELL INC.,
                                        ALL RIGHTS RESERVED

            This software is a copyrighted work and/or information protected as a trade
            secret. Legal rights of Honeywell Inc. in this software are distinct from
            ownership of any medium in which the software is embodied. Copyright or trade
            secret notices included must be reproduced in any copies authorized by
            Honeywell Inc. The information in this software is subject to change without
            notice and should not be considered as a commitment by Honeywell Inc.
----------------------------------------------------------------------------------------------------------------- */

#include "uaclient_t.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_MT > 0))

#ifdef _WIN32

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

#define sleep(SltX) taskDelay(SltX*sysClkRateGet())
#define close closesocket
#define MSG_DONTWAIT 0

#elif defined __linux

#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>
#include <cstring>

#define SOCKET int

#else
#error This module is implemented for Windows and Linux only
#endif

#include <future>
#include "icertificate_private_key_password_provider_t.h"
#include "icertificate_rejected_list_listener_t.h"
#include "ilog_listener_t.h"
#include "inode_method_handler_t.h"
#include "inode_value_attribute_reader_writer_t.h"
#include "ioperation_complete_listener_t.h"
#include "ithread_pool_t.h"
#include "itimer_provider_t.h"
#include "itransaction_listener_t.h"
#include "safe_ref_count_t.h"
#include "opcua_build_info_t.h"
#include "opcua_message_security_mode_t.h"
#include "opcua_user_token_policy_t.h"
#include "iaddress_space_t.h"
#include "certificate_generation_parameters_t.h"
#include "iclient_core_t.h"
#include "intrusive_ptr_t.h"
#include "irunnable_t.h"
#include "timer_provider_t.h"
#include "thread_pool_t.h"
#include "opcua_find_servers_response_t.h"
#include "opcua_get_endpoints_response_t.h"
#include "opcua_read_response_t.h"
#include "client_session_parameters_t.h"
#include "iclient_user_certificate_t.h"
#include "prng.h"
#include "opcua_register_server_request_t.h"
#include "safe_intrusive_list_t.h"

namespace uasdk
{

  class OperationCompleteListener_t : public IOperationCompleteListener_t, public Allocatable_t
  {
  private:
    std::promise<Status_t> opCompletePromise;

  public:
    OperationCompleteListener_t() {}

    Status_t WaitForResult(void)
    {
      std::future<Status_t> f = opCompletePromise.get_future();
      f.wait();
      return f.get();
    }

    virtual void OperationComplete(Status_t result)
    {
      opCompletePromise.set_value(result);
    }

  };

  uasdk::Status_t UAClient_t::TcpConnectionInitiator_t::ResolveEndpoint(
    const String_t& endpointUrl,
    sockaddr_in& address)
  {
    //Really simple but crude URL parser

    //Check that input is non-zero
    if (endpointUrl.Length() <= 0)
    {
      return OpcUa_BadTcpEndpointUrlInvalid;
    }

    //Null terminate the URL
    Array_t<char> url;
    Status_t status = url.Initialise(endpointUrl.Length() + 1);
    if (status.IsBad())
    {
      return status;
    }

    memcpy(url.Value(), endpointUrl.Payload().Data(), endpointUrl.Length());
    url[endpointUrl.Length()] = '\0';

    //Validate presence of protocol identifier at start of string
    const char PROTOCOL[] = "opc.tcp://";
    const char* protocol = strstr(url.Value(), PROTOCOL);
    if (!protocol || (protocol != url.Value()))
    {
      return OpcUa_BadTcpEndpointUrlInvalid;
    }

    char* remainder = url.Value() + sizeof(PROTOCOL) - 1;

    //Get port number
    char* portNumberColon = strstr(remainder, ":");
    if (!portNumberColon || ((portNumberColon - url.Value()) >= url.Size()))
    {
      return OpcUa_BadTcpEndpointUrlInvalid;
    }
    char* portNumber = portNumberColon + 1;

    char* endptr = 0;
    int port = strtol(portNumber, &endptr, 10);
    if ((port == 0) || (endptr == 0))
    {
      return OpcUa_BadTcpEndpointUrlInvalid;
    }

    //Truncate string to remove text after port number
    uintptr_t portNumberLength = endptr - portNumber;
    portNumber[portNumberLength] = '\0';

    //Truncate string to remove port number
    uintptr_t hostnameLength = portNumberColon - remainder;
    remainder[hostnameLength] = '\0';

    //Attempt to resolve hostname
    struct addrinfo hints, *servInfo;
    memset(&hints, '\0', sizeof(addrinfo));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    int result = getaddrinfo(remainder, portNumber, &hints, &servInfo);
    if ((result != 0) || !servInfo->ai_addr)
    {
      return OpcUa_BadTcpInternalError;
    }

    sockaddr_in* addr = (struct sockaddr_in*) servInfo->ai_addr;
    address = *addr;
    return OpcUa_Good;
  }

  void UAClient_t::TcpConnectionInitiator_t::Initialise(
    IntrusivePtr_t<UAClient_t>& client_,
    IntrusivePtr_t<FileDescriptors_t>& fileDescriptors_,
    IntrusivePtr_t<SafeIntrusiveList_t<TcpConnectionPlatform_t> >& connections_,
    IntrusivePtr_t<SafeIntrusiveQueue_t<UInt64_t> >& socketsToClose_)
  {
    client = client_;
    fileDescriptors = fileDescriptors_;
    connections = connections_;
    socketsToClose = socketsToClose_;
  }

  uasdk::Status_t UAClient_t::TcpConnectionInitiator_t::Connect(
    const String_t& endpointUrl,
    uint32_t timeoutInSecs,
    IntrusivePtr_t<ITcpConnectionCore_t>& connection)
  {
    IntrusivePtr_t<TcpConnectionPlatform_t> platformConnection = new SafeRefCount_t<TcpConnectionPlatform_t>();
    if (!platformConnection.is_set())
    {
      return OpcUa_BadOutOfMemory;
    }

    SOCKET newfd;

    /* Create a socket point */
    newfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (newfd < 0)
    {
      return OpcUa_BadTcpInternalError;
    }

#ifdef _WIN32
    {
      u_long iMode = 1;
      int iResult = ioctlsocket(newfd, FIONBIO, &iMode);
      if (iResult != NO_ERROR)
      {
        CONNECTION_LOG_ERROR("ioctlsocket failed with error: %ld", iResult);
        return OpcUa_BadTcpInternalError;
      }
    }
#else
    int flow_control = fcntl(newfd, F_GETFL);
    if (fcntl(newfd, F_SETFL, O_NONBLOCK | flow_control))
    {
      CONNECTION_LOG_ERROR("fcntl() error");
      close(newfd);
      return OpcUa_BadTcpInternalError;
    }
#endif

    sockaddr_in address;
    Status_t status = ResolveEndpoint(endpointUrl, address);
    if (status.IsBad())
    {
      return status;
    }

    /* Now connect to the server */
    if (connect(newfd, (struct sockaddr*)&address, sizeof(address)) < 0)
    {
#ifdef _WIN32
      int error = WSAGetLastError();
      if (error == WSAEWOULDBLOCK)
#else
      int error = errno;
      if (error == EINPROGRESS)
#endif
      {
        //Wait for connection to succeed or timeout
        fd_set write_fds;
        struct timeval timeout;

        if (timeoutInSecs == 0)
        {
          //Enforce some timeout if none is provided by the U/D
          timeoutInSecs = 20;
        }

        timeout.tv_sec = timeoutInSecs;
        timeout.tv_usec = 0;

        do
        {
          FD_ZERO(&write_fds);
          FD_SET(newfd, &write_fds);

          int selectResult = select((int)newfd + 1, NULL, &write_fds, NULL, &timeout);
          if ((selectResult > 0) && FD_ISSET(newfd, &write_fds))
          {
            //Socket is connected
            break;
          }
          else if (selectResult == 0)
          {
            close(newfd);
            return OpcUa_BadTimeout;
          }
#ifdef _WIN32
          else if (selectResult < 0)
#else
          else if ((selectResult < 0) && (errno != EINTR))
#endif
          {
            close(newfd);
            return OpcUa_BadTcpInternalError;
          }
        } while (true);
      }
      else
      {
        close(newfd);
        return OpcUa_BadTcpInternalError;
      }
    }

    status = platformConnection->Initialise(newfd, fileDescriptors, socketsToClose);
    if (status.IsGood())
    {
      platformConnection->CoreOpened(connection);
      status = connection->PlatformOpened(platformConnection);
      if (status.IsGood())
      {
        status = connections->AddToTail(*platformConnection);
        if (status.IsGood())
        {
          fileDescriptors->Add(newfd);
          fileDescriptors->AddToRead(newfd);

          if (newfd > client->fdmax.Value())
          { /* keep track of the maximum */
            client->fdmax.Value((int)newfd);
          }
        }
      }
    }

    return status;
  }


bool UAClient_t::IsPollDue(uint32_t* last_poll_time_ms, uint32_t* next_poll_time_ms, uint32_t serverCyclicRate)
{
  bool result = false;
  const int64_t INTERVAL = serverCyclicRate;
  int64_t time_now = UASDK_millisecond();
  int64_t last_poll_time = 0;
  if (last_poll_time_ms)
  {
    last_poll_time = *last_poll_time_ms;
  }

  int64_t next_poll_time = last_poll_time + INTERVAL;

  if (time_now < last_poll_time)
  {
    time_now += UINT32_MAX;
  }
  if (next_poll_time < last_poll_time)
  {
    next_poll_time += UINT32_MAX;
  }

  if (time_now >= next_poll_time)
  {
    result = true;

    do
    {
      next_poll_time += INTERVAL;
    } while (next_poll_time < time_now);

    if (last_poll_time_ms)
    {
      *last_poll_time_ms = (next_poll_time - INTERVAL) % UINT32_MAX;
    }

    if (next_poll_time_ms)
    {
      *next_poll_time_ms = next_poll_time % UINT32_MAX;
    }
  }

  return result;
}

suseconds_t UAClient_t::PollDelay(uint32_t last_poll_time_ms, uint32_t next_poll_time_ms)
{
  int64_t time_now = UASDK_millisecond();
  int64_t last_poll_time = last_poll_time_ms;
  int64_t next_poll_time = next_poll_time_ms;
  int64_t delay = 1;

  if (time_now < last_poll_time)
  {
    time_now += UINT32_MAX;
  }
  if (next_poll_time < last_poll_time)
  {
    next_poll_time += UINT32_MAX;
  }

  if (time_now < next_poll_time)
  {
    delay = (next_poll_time - time_now) * 1000;
  }

  return (suseconds_t)delay;
}

uasdk::IntrusivePtr_t<uasdk::TcpConnectionPlatform_t> UAClient_t::GetConnection(SafeIntrusiveList_t<TcpConnectionPlatform_t>& connections, SOCKET fd)
{
  connections.ResetCurrent();
  IntrusivePtr_t<TcpConnectionPlatform_t> connection;

  do
  {
    connection = connections.GetNext();
    if (connection.is_set())
    {
      if (connection->Socket() == fd)
      {
        return connection;
      }
    }
  } while (connection.is_set());
  return connection;
}

IntrusivePtr_t<IClientConfiguration_t> UAClient_t::CreateConfiguration(Status_t& result)
{
  return IClientCore_t::CreateConfiguration(result);
}

uasdk::Status_t UAClient_t::CreateAllocator(uint8_t* buffer, uint32_t bufferLengthInBytes, uint32_t maxAllocationSizeInBytes)
{
  return IClientCore_t::CreateAllocator(buffer, bufferLengthInBytes, maxAllocationSizeInBytes);
}

/*
 * Control methods
 */
Status_t UAClient_t::Initialise(IntrusivePtr_t<IClientConfiguration_t> configuration, uint32_t threadPoolSize)
{
  #if (UASDK_USE_SYSTEM_HEAP == 0)
    if (!Allocatable_t::Allocator())
    {
      UASDK_RETURN_BAD_STATUS(OpcUa_BadConfigurationError);
    }
  #endif

  quit.Value(false);

  Status_t status;
  core = IClientCore_t::Create(status);
  if (!core.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  IntrusivePtr_t<ThreadPool_t> threadPool_ = new SafeRefCount_t<ThreadPool_t>();
  if (!threadPool_.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }
  status = threadPool_->Initialise(threadPoolSize);
  if (status.IsBad())
  {
    return status;
  }
  threadPool = threadPool_;

  IntrusivePtr_t<TimerProvider_t> timerProvider_ = new SafeRefCount_t<TimerProvider_t>();
  if (!timerProvider_.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }
    status = timerProvider_->Initialise(configuration->ClientCyclicRateInMs());
  if (status.IsBad())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  timerProvider = timerProvider_;

  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  status = core->Initialise(configuration, this, threadPool, timerProvider, callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  if (status.IsBad())
  {
    return status;
  }

#ifdef _WIN32
  {
    WORD wVersionRequested;
    WSADATA wsaData;
    int err;

    /* Use the MAKEWORD(lowbyte, highbyte) macro declared in Windef.h */
    wVersionRequested = MAKEWORD(2, 2);

    err = WSAStartup(wVersionRequested, &wsaData);
    if (err != 0)
    {
      /* Tell the user that we could not find a usable */
      /* Winsock DLL.                                  */
      printf("WSAStartup failed with error: %d\n", err);
      return OpcUa_BadTcpInternalError;
    }
  }
#endif

  tcpipThread = std::thread(&UAClient_t::TcpipRun, this, core, timerProvider);

  return OpcUa_Good;
}

Status_t UAClient_t::Start(const String_t& license)
{
  UASDK_UNUSED(license);
  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->Start(callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  return callbackOpComplete->WaitForResult();
}

Status_t UAClient_t::Stop(void)
{
  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->Stop(callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  return callbackOpComplete->WaitForResult();
}

uasdk::Status_t UAClient_t::Poll(void)
{
  //return OpcUa_BadNotSupported;
  std::this_thread::sleep_for(std::chrono::milliseconds(1));
  return OpcUa_Good;
}

uasdk::Status_t UAClient_t::Terminate(void)
{
  Status_t result;

  Status_t status = threadPool->Shutdown();
  if (status.IsBad())
  {
    result = status;
  }

  quit.Value(true);
  if (tcpipThread.joinable())
  {
    tcpipThread.join();
  }

  status = timerProvider->Shutdown();
  if (status.IsBad())
  {
    result = status;
  }

  return core->Shutdown();
}

/*
 * Configuration methods
 */
IntrusivePtr_t<IClientConfiguration_t> UAClient_t::GetConfiguration(Status_t& result)
{
  if (core.is_set())
  {
    return core->GetConfiguration(result);
  }
  result = OpcUa_BadConfigurationError;
  IntrusivePtr_t<IClientConfiguration_t> empty;
  return empty;
}

/*
 * Security methods
 */
uasdk::Status_t UAClient_t::SecurityValidateServerCertificate(
  const ByteString_t& certificateChainDer,
  const ClientCertificateValidationOptions_t& options,
  const String_t& hostName,
  const String_t& uri,
  SecurityPolicy_t requestedPolicy,
  bool validateTrust,
  ByteString_t& rejectedCertificate)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);
  return core->SecurityValidateServerCertificate(
    certificateChainDer,
    options,
    hostName,
    uri,
    requestedPolicy,
    validateTrust,
    rejectedCertificate);
}

uasdk::Status_t UAClient_t::SecurityAddServerCertificateToTrustList(const ByteString_t& certificateDER)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);

  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->SecurityAddServerCertificateToTrustList(
    certificateDER,
    callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  return status;
}

Status_t UAClient_t::SecurityValidateApplicationInstanceCertificate(SecurityPolicy_t securityPolicy)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);
  return core->SecurityValidateApplicationInstanceCertificate(securityPolicy);
}

Status_t UAClient_t::SecurityCreateSelfSignedApplicationInstanceCertificate(
    IntrusivePtr_t<const CertificateGenerationParameters_t> parameters)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);

  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->SecurityCreateSelfSignedApplicationInstanceCertificate(parameters,
                                                                                 callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  return status;
}

Status_t UAClient_t::SecurityCreateCertificateDirectoryStores(void)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);

  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->SecurityCreateCertificateDirectoryStores(callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  return status;
}

Status_t UAClient_t::SecurityRefreshApplicationCertificateDirectoryStores(void)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);

  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->SecurityRefreshCertificateDirectoryStores(UA_CERTIFICATE_GROUP_DEFAULT_APPLICATION_GROUP,
                                                                    callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  return status;
}

Status_t UAClient_t::SecurityRefreshUserCertificateDirectoryStores(void)
{
  UASDK_RETURN_UNEXPECTED_IF_NULL(core);

  IntrusivePtr_t<OperationCompleteListener_t> callbackOpComplete = new SafeRefCount_t<OperationCompleteListener_t>();
  if (!callbackOpComplete.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  Status_t status = core->SecurityRefreshCertificateDirectoryStores(UA_CERTIFICATE_GROUP_DEFAULT_USER_GROUP,
                                                                    callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  return status;
}

Status_t UAClient_t::FindServers(
  const IntrusivePtr_t<FindServersRequest_t> request,
  IntrusivePtr_t<FindServersResponse_t>& response)
{
  return core->FindServers(request, response);
}

Status_t UAClient_t::BeginFindServers(
  const IntrusivePtr_t<FindServersRequest_t> request,
  IntrusivePtr_t<IFindServersComplete_t> completeCallback)
{
  return core->BeginFindServers(request, completeCallback);
}

uasdk::Status_t UAClient_t::GetEndpoints(const IntrusivePtr_t<GetEndpointsRequest_t> request, IntrusivePtr_t<GetEndpointsResponse_t>& response)
{
  return core->GetEndpoints(request, response);
}

uasdk::Status_t UAClient_t::BeginGetEndpoints(const IntrusivePtr_t<GetEndpointsRequest_t> request, IntrusivePtr_t<IGetEndpointsComplete_t> completeCallback)
{
  return core->BeginGetEndpoints(request, completeCallback);
}

#if (UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES > 0)
Status_t UAClient_t::RegisterServer(const IntrusivePtr_t<const EndpointDescription_t> discoveryEndpointDescription, const IntrusivePtr_t<RegisterServerRequest_t> request, IntrusivePtr_t<RegisterServerResponse_t>& response)
{
  return core->RegisterServer(discoveryEndpointDescription, request, response);
}

Status_t UAClient_t::BeginRegisterServer(const IntrusivePtr_t<const EndpointDescription_t> discoveryEndpointDescription, const IntrusivePtr_t<RegisterServerRequest_t> request, IntrusivePtr_t<IRegisterServerComplete_t> completeCallback)
{
  return core->BeginRegisterServer(discoveryEndpointDescription, request, completeCallback);
}
#endif //UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES

Status_t UAClient_t::OpenChannel(IntrusivePtr_t<const EndpointDescription_t> serverEndpoint, IntrusivePtr_t<const Ref_t<ClientChannelParameters_t> > optionalParameters, IntrusivePtr_t<IClientChannel_t>& channel)
{
  return core->OpenChannel(serverEndpoint, optionalParameters, channel);
}

Status_t UAClient_t::BeginOpenChannel(uintptr_t requestId, IntrusivePtr_t<const EndpointDescription_t> serverEndpoint, IntrusivePtr_t<const Ref_t<ClientChannelParameters_t> > optionalParameters, IntrusivePtr_t<IOpenChannelComplete_t> onComplete)
{
  return core->BeginOpenChannel(requestId, serverEndpoint, optionalParameters, onComplete);
}

Status_t UAClient_t::EstablishAnonymousSession(
  IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
  IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
  IntrusivePtr_t<IClientSession_t>& session)
{
  return core->EstablishAnonymousSession(serverEndpoint, optionalParameters, session);
}

uasdk::Status_t UAClient_t::BeginEstablishAnonymousSession(uint32_t requestId, IntrusivePtr_t<const EndpointDescription_t> serverEndpoint, IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters, IntrusivePtr_t<IEstablishSessionComplete_t> completeCallback)
{
  return core->BeginEstablishAnonymousSession(requestId, serverEndpoint, optionalParameters, completeCallback);
}

Status_t UAClient_t::EstablishUsernamePasswordSession(
  IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
  IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
  const String_t& username,
  const String_t& password,
  IntrusivePtr_t<IClientSession_t>& session)
{
  return core->EstablishUsernamePasswordSession(serverEndpoint, optionalParameters, username, password, session);
}

uasdk::Status_t UAClient_t::BeginEstablishUsernamePasswordSession(uint32_t requestId, IntrusivePtr_t<const EndpointDescription_t> serverEndpoint, IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters, const String_t& username, const String_t& password, IntrusivePtr_t<IEstablishSessionComplete_t> completeCallback)
{
  return core->BeginEstablishUsernamePasswordSession(requestId, serverEndpoint, optionalParameters, username, password, completeCallback);
}

uasdk::Status_t UAClient_t::EstablishUserCertificateSession(IntrusivePtr_t<const EndpointDescription_t> serverEndpoint, IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters, IntrusivePtr_t<const IClientUserCertificate_t> userCertificate, IntrusivePtr_t<IClientSession_t>& session)
{
  return core->EstablishUserCertificateSession(serverEndpoint, optionalParameters, userCertificate, session);
}

uasdk::Status_t UAClient_t::BeginEstablishUserCertificateSession(uint32_t requestId, IntrusivePtr_t<const EndpointDescription_t> serverEndpoint, IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters, IntrusivePtr_t<const IClientUserCertificate_t> userCertificate, IntrusivePtr_t<IEstablishSessionComplete_t> completeCallback)
{
  return core->BeginEstablishUserCertificateSession(requestId, serverEndpoint, optionalParameters, userCertificate, completeCallback);
}

void UAClient_t::TcpipRun(IntrusivePtr_t<IClientCore_t> core, IntrusivePtr_t<ITimerProvider_t> timerProvider)
{
  UASDK_RETURN_IF_NULL(core);
  UASDK_RETURN_IF_NULL(timerProvider);

  IntrusivePtr_t<UAClient_t> me = this;

  Status_t status;

  IntrusivePtr_t<FileDescriptors_t> fileDescriptors;
  IntrusivePtr_t<SafeIntrusiveList_t<TcpConnectionPlatform_t> > connections;
  IntrusivePtr_t<SafeIntrusiveQueue_t<UInt64_t> > socketsToClose;

  //TODO error handling
  fileDescriptors = new SafeRefCount_t<FileDescriptors_t>();
  if (!fileDescriptors.is_set())
  {
    return;
  }
  status = fileDescriptors->Initialise();
  if (status.IsBad())
  {
    return;
  }

  connections = new SafeRefCount_t<SafeIntrusiveList_t<TcpConnectionPlatform_t> >();
  if (!connections.is_set())
  {
    return;
  }
  status = connections->Initialise();
  if (status.IsBad())
  {
    return;
  }

  socketsToClose = new SafeRefCount_t<SafeIntrusiveQueue_t<UInt64_t> >();
  if (!socketsToClose.is_set())
  {
    return;
  }
  status = socketsToClose->Initialise();
  if (status.IsBad())
  {
    return;
  }

  tcpConnectionInitiator = new SafeRefCount_t<TcpConnectionInitiator_t>();
  if (!tcpConnectionInitiator.is_set())
  {
    return;
  }

  tcpConnectionInitiator->Initialise(me, fileDescriptors, connections, socketsToClose);
  IntrusivePtr_t<IClientConfiguration_t> configuration = core->GetConfiguration(status);
  if (!configuration.is_set())
  {
    return;
  }
  configuration->TcpConnectionInitiator(tcpConnectionInitiator);

  /* newly accept()ed socket descriptor */
  SOCKET newfd = 0;

  fd_set write_fds;
  fd_set read_fds;
  fd_set error_fds;

#ifdef __linux
  int i;
#else
  u_int i;
#endif

  UASDK_RETURN_IF_NULL(core->GetConfiguration(status));
  uint32_t clientCyclicRateInMs = core->GetConfiguration(status)->ClientCyclicRateInMs();
  uint32_t last_poll_time_ms = UASDK_millisecond();
  uint32_t next_poll_time_ms = last_poll_time_ms + clientCyclicRateInMs;

  /* select() timeout */
  struct timeval timeout;

  IsPollDue(&last_poll_time_ms, &next_poll_time_ms, clientCyclicRateInMs);

  /* loop */
  while (quit.Value() == false)
  {
    /* copy it */
    error_fds = fileDescriptors->GetMaster();
    read_fds = fileDescriptors->GetRead();
    write_fds = fileDescriptors->GetWrite();

    timeout.tv_sec = 0;
    timeout.tv_usec = PollDelay(last_poll_time_ms, next_poll_time_ms);

    /* Wait until a network event or the polling interval times out */
    if (select(fdmax.Value() + 1, &read_fds, &write_fds, &error_fds, &timeout) == -1)
    {
#ifdef _WIN32
      CONNECTION_LOG_ERROR("Tcpip_run(), Client-select() error");
#else
      CONNECTION_LOG_ERROR("Tcpip_run(), Client-select() error, errno: %d", errno);
      if (errno == EINTR)
      {
        continue;
      }
#endif
    }

    /* Check for errors */
#ifdef _WIN32
    for (i = 0; i < error_fds.fd_count; i++)
    {
      SOCKET fd = error_fds.fd_array[i];
#else
    for (i = 0; i <= fdmax.Value(); i++)
    {
      int fd = i;
#endif
      if (FD_ISSET(fd, &error_fds))
      {
        CONNECTION_LOG_ERROR("client: socket has failed, closing connection");

        IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(*connections, fd);
        if (connection.is_set())
        {
          connection->Error(OpcUa_BadConnectionClosed);
          connections->RemoveSpecific(*connection);
          connection->Delete();
        }
      }
    }

    /* Close sockets requested by SDK */
    IntrusivePtr_t<UInt64_t> socketToClose = socketsToClose->Pop();
    while (socketToClose.is_set())
    {
#ifdef _WIN32
      close(static_cast<SOCKET>(socketToClose->Value()));
      fileDescriptors->Remove(static_cast<SOCKET>(socketToClose->Value()));
      IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(*connections, static_cast<SOCKET>(socketToClose->Value()));
#else
      close(socketToClose->Value());
      fileDescriptors->Remove(socketToClose->Value());
      IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(*connections, socketToClose->Value());
#endif  //_WIN32
      if (connection.is_set())
      {
        connections->RemoveSpecific(*connection);
        connection->Delete();
      }
      socketToClose = socketsToClose->Pop();
    }

    /* Communicate network ready to core */
#ifdef _WIN32
    for (i = 0; i < write_fds.fd_count; i++)
    {
      SOCKET fd = write_fds.fd_array[i];
#else
    for (i = 0; i <= fdmax.Value(); i++)
    {
      int fd = i;
#endif
      if (FD_ISSET(fd, &write_fds))
      {
        fileDescriptors->RemoveFromWrite(fd);

        IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(*connections, fd);
        if (connection.is_set())
        {
          connection->NetworkReady();
        }
      }
    }

    /* Communicate data available to core */
#ifdef _WIN32
    for (i = 0; i < read_fds.fd_count; i++)
    {
      SOCKET fd = read_fds.fd_array[i];
#else
    for (i = 0; i <= fdmax.Value(); i++)
    {
      int fd = i;
#endif
      if (FD_ISSET(fd, &read_fds))
      {
        IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(*connections, fd);
        if (connection.is_set())
        {
          connection->DataAvailable();
        }
      }
    }

    if (IsPollDue(&last_poll_time_ms, &next_poll_time_ms, clientCyclicRateInMs))
    {
      timerProvider->Poll();
    }

    //Delay for about 1ms so that we do not burn CPU cycles while waiting for data to be consumed
    std::this_thread::sleep_for(std::chrono::milliseconds(1));

    }// while{quit.Value() == false)

   //Close all connections
  IntrusivePtr_t<TcpConnectionPlatform_t> connection;
  do
  {
    connection = connections->GetFirst();
    if (connection.is_set())
    {
      close(connection->Socket());
      connections->DeleteAtHead();
      connection->Delete();
    }

  } while (connection.is_set());

}

}

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_MT > 0))


