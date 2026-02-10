/* ----------------------------------------------------------------------------------------
                                        COPYRIGHT (c) 2009 - 2017
                                         HONEYWELL INC.,
                                        ALL RIGHTS RESERVED

            This software is a copyrighted work and/or information protected as a trade
            secret. Legal rights of Honeywell Inc. in this software are distinct from
            ownership of any medium in which the software is embodied. Copyright or trade
            secret notices included must be reproduced in any copies authorized by
            Honeywell Inc. The information in this software is subject to change without
            notice and should not be considered as a commitment by Honeywell Inc.
---------------------------------------------------------------------------------------- */

#include "uasdk_includes.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_ST > 0))

#include "uaclient_t.h"

#ifdef __linux
#include <netdb.h>
#endif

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

namespace uasdk
{

  //TODO Deprecate this
  class OperationCompleteListener_t : public IOperationCompleteListener_t, public Allocatable_t
  {
  private:
    IntrusivePtr_t<IThreadPool_t> threadPool;
    bool isComplete;
    Status_t result;

  public:
    OperationCompleteListener_t() : isComplete(false) {}

    Status_t Initialise(IntrusivePtr_t<IThreadPool_t>& threadPool_)
    {
      UASDK_ASSERT(threadPool_.is_set());
      UASDK_RETURN_UNEXPECTED_IF_NULL(threadPool_);
      threadPool = threadPool_;

      return OpcUa_Good;
    }

    Status_t WaitForResult(void)
    {
      UASDK_RETURN_UNEXPECTED_IF_NULL(threadPool);

      Status_t status;
      do
      {
        if (isComplete)
        {
          return OpcUa_Good;
        }
        status = threadPool->Operate();

      } while (status.IsGood());

      UASDK_RETURN_BAD_STATUS(OpcUa_BadUnexpectedError);
    }

    virtual void OperationComplete(Status_t result_)
    {
      result = result_;
      isComplete = true;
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

  void UAClient_t::TcpConnectionInitiator_t::Initialise(IntrusivePtr_t<UAClient_t>& client_)
  {
    client = client_;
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
    newfd = socket(AF_INET, SOCK_STREAM, 0);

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

    status = platformConnection->Initialise(newfd, client->master, client->master_read_fds, client->master_write_fds, client->connections);
    if (status.IsGood())
    {
      platformConnection->CoreOpened(connection);
      status = connection->PlatformOpened(platformConnection);
      if (status.IsGood())
      {
        status = client->connections.AddToTail(*platformConnection);
#ifndef _WIN32
        if (status.IsGood())
        {
          if (newfd > client->fdmax)
          { /* keep track of the maximum */
            client->fdmax = newfd;
          }
        }
#endif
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

uasdk::IntrusivePtr_t<uasdk::TcpConnectionPlatform_t> UAClient_t::GetConnection(SOCKET fd)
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

UAClient_t::UAClient_t()
{
  fdmax = 0;
  FD_ZERO(&master);
  FD_ZERO(&master_read_fds);
  FD_ZERO(&master_write_fds);

  last_poll_time_ms = UASDK_millisecond();
  next_poll_time_ms = last_poll_time_ms + 50;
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
Status_t UAClient_t::Initialise(IntrusivePtr_t<IClientConfiguration_t> configuration)
{
  #if (UASDK_USE_SYSTEM_HEAP == 0)
    if (!Allocatable_t::Allocator())
    {
      UASDK_RETURN_BAD_STATUS(OpcUa_BadConfigurationError);
    }
  #endif

#ifdef _WIN32
    {
      WORD wVersionRequested;
      WSADATA wsaData;
      int err;

      /* Use the MAKEWORD(lowbyte, highbyte) macro declared in Windef.h */
      wVersionRequested = MAKEWORD(2, 2);

      err = WSAStartup(wVersionRequested, &wsaData);
      if (err != 0) {
        /* Tell the user that we could not find a usable */
        /* Winsock DLL.                                  */
        return OpcUa_BadTcpInternalError;
      }
    }
#endif

  Status_t status;
  core = IClientCore_t::Create(status);
  if (!core.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  threadPool = new SafeRefCount_t<ThreadPool_t>();
  if (!threadPool.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }

  IntrusivePtr_t<TimerProvider_t> timerProvider_ = new SafeRefCount_t<TimerProvider_t>();
  if (!timerProvider_.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }
    status = timerProvider_->Initialise();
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
  callbackOpComplete->Initialise(threadPool);

  tcpConnectionInitiator = new SafeRefCount_t<TcpConnectionInitiator_t>();
  if (!tcpConnectionInitiator.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }
  IntrusivePtr_t<UAClient_t> me = this;
  tcpConnectionInitiator->Initialise(me);
  configuration->TcpConnectionInitiator(tcpConnectionInitiator);

  status = core->Initialise(configuration, me, threadPool, timerProvider, callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  status = callbackOpComplete->WaitForResult();
  if (status.IsBad())
  {
    return status;
  }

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
  callbackOpComplete->Initialise(threadPool);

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
  callbackOpComplete->Initialise(threadPool);

  Status_t status = core->Stop(callbackOpComplete);
  if (status.IsBad())
  {
    return status;
  }

  return callbackOpComplete->WaitForResult();
}

uasdk::Status_t UAClient_t::Terminate(void)
{
  Status_t result;

  //Server is shutting down so close all sockets and signal server core
  IntrusivePtr_t<TcpConnectionPlatform_t> connection = connections.GetFirst();
  while (connection.is_set())
  {
    connection->Close();
    connections.DeleteCurrent();
    connection = connections.GetFirst();
  }

  Status_t status;
  do
  {
    status = threadPool->Operate();
  } while (status.IsGood());

  status = threadPool->Shutdown();
  if (status.IsBad())
  {
    result = status;
  }

  status = timerProvider->Shutdown();
  if (status.IsBad())
  {
    result = status;
  }

  return core->Shutdown();
}

Status_t UAClient_t::Poll(void)
{
  return TcpipRun();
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
  callbackOpComplete->Initialise(threadPool);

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

/*
 * Security methods
 */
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
  callbackOpComplete->Initialise(threadPool);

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
  callbackOpComplete->Initialise(threadPool);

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
  callbackOpComplete->Initialise(threadPool);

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
  callbackOpComplete->Initialise(threadPool);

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
Status_t UAClient_t::RegisterServer(const IntrusivePtr_t<const EndpointDescription_t> discoveryServerEndpoint, const IntrusivePtr_t<RegisterServerRequest_t> request, IntrusivePtr_t<RegisterServerResponse_t>& response)
{
  return core->RegisterServer(discoveryServerEndpoint, request, response);
}

Status_t UAClient_t::BeginRegisterServer(const IntrusivePtr_t<const EndpointDescription_t> discoveryServerEndpoint, const IntrusivePtr_t<RegisterServerRequest_t> request, IntrusivePtr_t<IRegisterServerComplete_t> completeCallback)
{
  return core->BeginRegisterServer(discoveryServerEndpoint, request, completeCallback);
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

Status_t UAClient_t::TcpipRun(void)
{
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

  Status_t status;
  IntrusivePtr_t<IClientConfiguration_t> configuration = core->GetConfiguration(status);
  UASDK_RETURN_UNEXPECTED_IF_NULL(configuration);
  uint32_t serverCyclicRateInMs = configuration->ClientCyclicRateInMs();

  /* select() timeout */
  struct timeval timeout;

  /* copy it */
  error_fds = master;
  read_fds = master_read_fds;
  write_fds = master_write_fds;

  timeout.tv_sec = 0;
  timeout.tv_usec = PollDelay(last_poll_time_ms, next_poll_time_ms);

  /* Wait until a network event or the polling interval times out */
  if (select(fdmax + 1, &read_fds, &write_fds, &error_fds, &timeout) == -1)
  {
#ifdef _WIN32
    CONNECTION_LOG_ERROR("Tcpip_run(), Server-select() error");
#else
    CONNECTION_LOG_ERROR("Tcpip_run(), Server-select() error, errno: %d", errno);
    if (errno == EINTR)
    {
      return OpcUa_Good;
    }
#endif
  }

  /* Check for errors */
#ifdef _WIN32
  for (i = 0; i < error_fds.fd_count; i++)
  {
    SOCKET fd = error_fds.fd_array[i];
#else
  for (i = 0; i <= fdmax; i++)
  {
    int fd = i;
#endif
    if (FD_ISSET(fd, &error_fds))
    {
      CONNECTION_LOG_ERROR("server: socket has failed, closing connection");

      IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(fd);
      if (connection.is_set() && connection->CoreConnection().is_set())
      {
        connection->CoreConnection()->Error(OpcUa_BadConnectionClosed);
        connections.RemoveSpecific(*connection);
      }
    }
  }

  /* Communicate network ready to core */
#ifdef _WIN32
  for (i = 0; i < write_fds.fd_count; i++)
  {
    SOCKET fd = write_fds.fd_array[i];
#else
  for (i = 0; i <= fdmax; i++)
  {
    int fd = i;
#endif
    if (FD_ISSET(fd, &write_fds))
    {
      FD_CLR(fd, &master_write_fds);

      IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(fd);
      if (connection.is_set() && connection->CoreConnection().is_set())
      {
#ifndef _WIN32
        CONNECTION_LOG_INFO("NetworkReady() on socket %d", fd);
#endif
        connection->CoreConnection()->NetworkReady();
      }
    }
  }

  /* Communicate data available to core */
#ifdef _WIN32
  for (i = 0; i < read_fds.fd_count; i++)
  {
    SOCKET fd = read_fds.fd_array[i];
#else
  for (i = 0; i <= fdmax; i++)
  {
    int fd = i;
#endif
    if (FD_ISSET(fd, &read_fds))
    {
      FD_CLR(fd, &master_read_fds);
      IntrusivePtr_t<TcpConnectionPlatform_t> connection = GetConnection(fd);
      if (connection.is_set() && connection->CoreConnection().is_set())
      {
#ifndef _WIN32
        CONNECTION_LOG_INFO("DataAvailable() on socket %d", fd);
#endif
        connection->CoreConnection()->DataAvailable();
      }
    }
  }

  if (IsPollDue(&last_poll_time_ms, &next_poll_time_ms, serverCyclicRateInMs))
  {
    timerProvider->Poll();
  }

  do
  {
    status = threadPool->Operate();
  } while (status.IsGood());

  return OpcUa_Good;
  }
    
  }

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_ST > 0))
