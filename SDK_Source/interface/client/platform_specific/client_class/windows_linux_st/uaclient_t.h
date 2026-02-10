/* ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                                        COPYRIGHT (c) 2009 - 2017
                                         HONEYWELL INC.,
                                        ALL RIGHTS RESERVED

            This software is a copyrighted work and/or information protected as a trade
            secret. Legal rights of Honeywell Inc. in this software are distinct from
            ownership of any medium in which the software is embodied. Copyright or trade
            secret notices included must be reproduced in any copies authorized by
            Honeywell Inc. The information in this software is subject to change without
            notice and should not be considered as a commitment by Honeywell Inc.
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////// */

#ifndef _UACLIENT_T_H_
#define _UACLIENT_T_H_

#include "uasdk_includes.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_ST > 0))

#ifdef _WIN32

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

#define sleep(SltX) taskDelay(SltX*sysClkRateGet())
#define suseconds_t long
#define close closesocket
#define MSG_DONTWAIT 0

#elif defined __linux

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>

#define SOCKET int

#else
#error This module is implemented for Windows and Linux only
#endif

#include <stdio.h>
#include <string.h>
#include "ithread_pool_t.h"
#include "tcp_connection_platform_t.h"
#include "itcp_connection_core_t.h"
#include "iclient_core_t.h"
#include "intrusive_list_t.h"
#include "safe_ref_count_t.h"
#include "irunnable_t.h"
#include "itimer_provider_t.h"
#include "iclient_configuration_t.h"
#include "scoped_ptr_t.h"
#include "intrusive_ptr_t.h"
#include "opcua_message_security_mode_t.h"
#include "intrusive_embedded_queue_t.h"
#include "irunnable_t.h"
#include "itimer_provider_t.h"
#include "ithread_pool_t.h"
#include "itcp_connection_initiator_t.h"
#include "opcua_find_servers_request_t.h"
#include "iclient_servicesets_callbacks_t.h"
#include "iclient_session_t.h"
#include "iapplication_t.h"
#include "opcua_get_endpoints_request_t.h"

namespace uasdk
{

	struct ClientSessionParameters_t;
	class IClientUserCertificate_t;

	/** \addtogroup grpClient
	*@{*/

	 /*****************************************************************************/
	 /** \brief UA Client
	  * A class that integrate the UA Client implementations.
	  *
	  */
	class UAClient_t : public Allocatable_t, public IApplication_t
	{
	private:
		class TcpConnectionInitiator_t : public ITcpConnectionInitiator_t
		{
			IntrusivePtr_t<UAClient_t> client;

		private:
			Status_t ResolveEndpoint(
				const String_t& endpointUrl,
				sockaddr_in& address);

		public:

			void Initialise(IntrusivePtr_t<UAClient_t>& client);

			virtual Status_t Connect(
				const String_t& endpointUrl,
        uint32_t timeoutInSecs,
				IntrusivePtr_t<ITcpConnectionCore_t>& connection);
		};

		friend class TcpConnectionInitiator_t;

		IntrusivePtr_t<TcpConnectionInitiator_t> tcpConnectionInitiator;

		/*****************************************************************************/
		/* @var IntrusivePtr_t<IServerCore_t> core
		 * Intrusive pointer to the Server core
		 *
		 */
		IntrusivePtr_t<IClientCore_t> core;

		/*****************************************************************************/
		/* @var IntrusivePtr_t<IThreadPool_t> threadPool
		 * Intrusive pointer to the thread pool
		 *
		 */
		IntrusivePtr_t<IThreadPool_t> threadPool;

		/*****************************************************************************/
		/* @var IntrusiveEmbeddedQueue_t<IRunnable_t> runQueue
		 * Intrusive pointer to the run queue
		 *
		 */
		IntrusiveEmbeddedQueue_t<IRunnable_t> runQueue;

		/*****************************************************************************/
		/* @var IntrusivePtr_t<ITimerProvider_t> timerProvider
		 * Intrusive pointer to the timer provider
		 *
		 */
		IntrusivePtr_t<ITimerProvider_t> timerProvider;

		int fdmax;
		fd_set master;
		fd_set master_write_fds;
		fd_set master_read_fds;

		uint32_t last_poll_time_ms;
		uint32_t next_poll_time_ms;

		IntrusiveList_t<TcpConnectionPlatform_t> connections;

		bool IsPollDue(uint32_t* last_poll_time_ms, uint32_t* next_poll_time_ms, uint32_t serverCyclicRate);

		suseconds_t PollDelay(uint32_t last_poll_time_ms, uint32_t next_poll_time_ms);

		IntrusivePtr_t<TcpConnectionPlatform_t> GetConnection(SOCKET fd);

		Status_t TcpipRun(void);

	public:
		UAClient_t();

		virtual ~UAClient_t() {};

		/*****************************************************************************/
		/** \brief Create the Server Configuration
		 *
		 * @param[out] result
		 * The result of the Server configuration creation status
		 *
		 * @return
		 * An intrusive reference counting Boost-style smart pointer to the
		 * IServerConfiguration_t. The caller must test the pointer
		 * before dereferencing it.
		 *
		 */
		static IntrusivePtr_t<IClientConfiguration_t> CreateConfiguration(Status_t& result);

		/*****************************************************************************/
		/** \brief Create the allocator
		 *
		 * @param[out] uint8_t* buffer
		 *  Allocator Buffer
		 *
		 * @param[out] uint32_t bufferLengthInBytes
		 * Buffer length in bytes
		 *
		 * @param[out] uint32_t maxAllocationSizeInBytes
		 *  Maximum allocation size in bytes
		 *
		 * @return
		 * Status of the operation
		 *
		 */
		static Status_t CreateAllocator(uint8_t* buffer, uint32_t bufferLengthInBytes, uint32_t maxAllocationSizeInBytes);

		/*****************************************************************************/
		/** \brief Initialize the Server
		 *
		 * @param[in] configuration
		 * The Server configuration. An intrusive reference counting Boost-style smart
		 * pointer to the IServerConfiguration_t.
		 *
		 * @return
		 * Status of the Initialize operation.
		 *
		 */
		Status_t Initialise(IntrusivePtr_t<IClientConfiguration_t> configuration);

		/*****************************************************************************/
		/** \brief Start the Server
		 *
		 * @param[in] license
		 * The Server License
		 *
		 * @return
		 * Status of the Initialize operation.
		 *
		 */
		Status_t Start(const String_t& license);

		/*****************************************************************************/
		/** \brief Stop the server
		 *
		 * @return
		 * Status of the Initialize operation.
		 *
		 */
		Status_t Stop(void);

		/*****************************************************************************/
		/** \brief Terminate the server
		*
		* @return
		* Status of the Initialize operation.
		*
		*/
		Status_t Terminate(void);

		/*****************************************************************************/
		/** \brief Run the server
		*
		* @return
		* Status of the operation.
		*
		*/
		Status_t Poll(void);

		/*****************************************************************************/
		/** \brief Get the Server Configuration
		*
		* @param[out] result
		* The result of the get Server configuration status
		*
		* @return
		* An intrusive reference counting Boost-style smart pointer to the
		* IServerConfiguration_t. The caller must test the pointer
		* before dereferencing it.
		*
		*/
		IntrusivePtr_t<IClientConfiguration_t> GetConfiguration(Status_t& result);

    /*****************************************************************************/
    /** \brief Validate a server certificate
    *
    * @param[in] certificateChainDer
    * The server certificate chain
    *
    * @param[in] options
    * The validation options
    *
    * @param[in] hostName
    * The server hostName
    *
    * @param[in] uri
    * The server uri
    *
    * @param[in] requestedPolicy
    * The security policy to validate for
    *
    * @param[in] validateTrust
    * Also check trust
    *
    * @param[out] rejectedCertificate
    * The certificate stripped of chained certificates on failure
    *
    * @return
    * Status of the operation.
    */
    virtual Status_t SecurityValidateServerCertificate(
      const ByteString_t& certificateChainDer,
      const ClientCertificateValidationOptions_t& options,
      const String_t& hostName,
      const String_t& uri,
      SecurityPolicy_t requestedPolicy,
      bool validateTrust,
      ByteString_t& rejectedCertificate);

    /*****************************************************************************/
    /** \brief Add a server certificate to the trust list
    *
    * @param[in] certificateDER
    * The certificate in DER format
    *
    * @return
    * Status of the operation.
    */
    virtual Status_t SecurityAddServerCertificateToTrustList(
      const ByteString_t& certificateDER);

		/*****************************************************************************/
		/** \brief Validate the application instance certificate based on the security policy
		 *
		 * @param[in] policy
		 * The Security policy configuration
		 *
		 * @return
		 * Status of the operation.
		 *
		 */
		Status_t SecurityValidateApplicationInstanceCertificate(SecurityPolicy_t securityPolicy);

		/*****************************************************************************/
		/** \brief Create the Self-signed application instance certificate
		 *
		 * @param[in] parameters
		 *  The Certificate generation Parameters
		 *
		 * @return
		 * Status of the operation.
		 *
		 */
		Status_t SecurityCreateSelfSignedApplicationInstanceCertificate(
			IntrusivePtr_t<const CertificateGenerationParameters_t> parameters);

		/*****************************************************************************/
		/** \brief Create the Certificate directory stores
		 *
		 * @return
		 * Status of the operation.
		 *
		 */
		Status_t SecurityCreateCertificateDirectoryStores(void);

		/*****************************************************************************/
		/** \brief Refresh the Application Certificate directory stores
		 *
		 * @return
		 * Status of the operation.
		 *
		 */
		Status_t SecurityRefreshApplicationCertificateDirectoryStores(void);

		/*****************************************************************************/
		/** \brief Refresh the User Certificate directory stores
		 *
		 * @return
		 * Status of the operation.
		 *
		 */
		Status_t SecurityRefreshUserCertificateDirectoryStores(void);

		/*****************************************************************************/
		/** \brief Find Ua Servers
		*
		* @param[in] request
		* Reference to FindServers request
		*
		* @param[in] response
		* Result of FindServers response
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t FindServers(
			const IntrusivePtr_t<FindServersRequest_t> request,
			IntrusivePtr_t<FindServersResponse_t>& response);

		/*****************************************************************************/
		/** \brief Begins async find servers operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to FindServers request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t BeginFindServers(
			const IntrusivePtr_t<FindServersRequest_t> request,
			IntrusivePtr_t<IFindServersComplete_t> onComplete);

		/*****************************************************************************/
		/** \brief Get available endpoints
		*
		* @param[in] request
		* Reference to GetEndpoints request
		*
		* @param[in] response
		* Result of GetEndpoints response
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t GetEndpoints(
			const IntrusivePtr_t<GetEndpointsRequest_t> request,
			IntrusivePtr_t<GetEndpointsResponse_t>& response);

		/*****************************************************************************/
		/** \brief Begins async get endpoints operation
		*
		* @param[in] request
		* Reference to FindServers request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t BeginGetEndpoints(
			const IntrusivePtr_t<GetEndpointsRequest_t> request,
			IntrusivePtr_t<IGetEndpointsComplete_t> onComplete);
#if (UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES > 0)
		/*****************************************************************************/
		/** \brief Register server
		*
    * @param[in] discoveryServerEndpoint
    * Endpoint description of discovery server
		*
		* @param[in] request
		* Reference to Register Server request
		*
		* @param[in] response
		* Result of Regiser server response
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t RegisterServer(
      const IntrusivePtr_t<const EndpointDescription_t> discoveryServerEndpoint,
			const IntrusivePtr_t<RegisterServerRequest_t> request,
			IntrusivePtr_t<RegisterServerResponse_t>& response);

		/*****************************************************************************/
		/** \brief Begins async register server operation
		*
    * @param[in] discoveryServerEndpoint
    * Endpoint description of discovery server
		*
		* @param[in] request
		* Reference to Register server request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t BeginRegisterServer(
      const IntrusivePtr_t<const EndpointDescription_t> discoveryServerEndpoint,
			const IntrusivePtr_t<RegisterServerRequest_t> request,
			IntrusivePtr_t<IRegisterServerComplete_t> onComplete);
#endif //UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES

    /*****************************************************************************/
    /** \brief Opens channel
    *
    * @param[in] serverEndpoint
    * Endpoint of the server
    *
    * @param[in] optionalParameters
    * Optional parameters for channel creation
    *
    * @param[out] channel
    * Created channel
    *
    * @return
    * Returns the status of the operation
    */
    Status_t OpenChannel(
      IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
      IntrusivePtr_t<const Ref_t<ClientChannelParameters_t> > optionalParameters,
      IntrusivePtr_t<IClientChannel_t>& channel);

    /*****************************************************************************/
    /** \brief Begins async channel creation
    *
    * @param[in] requestId
    * Async callback identifier
    *
    * @param[in] serverEndpoint
    * Endpoint of the server
    *
    * @param[in] optionalParameters
    * Optional parameters for channel creation
    *
    * @param[in] onComplete
    * Reference to Callback function when operation is complete
    *
    * @return
    * Returns the status of the operation
    */
    Status_t BeginOpenChannel(
      uintptr_t requestId,
      IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
      IntrusivePtr_t<const Ref_t<ClientChannelParameters_t> > optionalParameters,
      IntrusivePtr_t<IOpenChannelComplete_t> onComplete);
    
    /*****************************************************************************/
		/** \brief Creates Anonymous Session
		*
		* @param[in] serverEndpoint
		* Endpoint of the server
		*
		* @param[in] optionalParameters
		* Session parameters (eg.,timeout, etc.,)
		*
		* @param[out] session
		* Created Anonymous Session
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t EstablishAnonymousSession(
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			IntrusivePtr_t<IClientSession_t>& session);

		/*****************************************************************************/
		/** \brief Begins async anonymous session creation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] serverEndpoint
		* Endpoint of the server
		*
		* @param[in] optionalParameters
		* Session parameters (eg.,timeout, etc.,)
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t BeginEstablishAnonymousSession(
			uint32_t requestId,
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			IntrusivePtr_t<IEstablishSessionComplete_t> onComplete);


		/*****************************************************************************/
		/** \brief Creates Username/Password Session
		*
		* @param[in] serverEndpoint
		* Endpoint of the server
		*
		* @param[in] optionalParameters
		* Session parameters (eg.,timeout, etc.,)
		*
		* @param[in] username
		* Reference to Username of the session
		*
		* @param[in] password
		* Reference to Password of the session
		*
		* @param[out] session
		* Created Username/password Session
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t EstablishUsernamePasswordSession(
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			const String_t& username,
			const String_t& password,
			IntrusivePtr_t<IClientSession_t>& session);

		/*****************************************************************************/
		/** \brief Begins async username/password session creation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] serverEndpoint
		* Endpoint of the server
		*
		* @param[in] optionalParameters
		* Session parameters (eg.,timeout, etc.,)
		*
		* @param[in] username
		* Reference to Username of the session
		*
		* @param[in] password
		* Reference to Password of the session
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t BeginEstablishUsernamePasswordSession(
			uint32_t requestId,
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			const String_t& username,
			const String_t& password,
			IntrusivePtr_t<IEstablishSessionComplete_t> onComplete);

		/*****************************************************************************/
		/** \brief Create User certificate session operation
		*
		* @param[in] serverEndpoint
		* Endpoint of the server
		*
		* @param[in] optionalParameters
		* Session parameters (eg.,timeout, etc.,)
		*
		* @param[in] userCertificate
		* Reference to User certificate
		*
		* @param[out] session
		* Created Anonymous Session
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t EstablishUserCertificateSession(
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			IntrusivePtr_t<const IClientUserCertificate_t> userCertificate,
			IntrusivePtr_t<IClientSession_t>& session);

		/*****************************************************************************/
		/** \brief Begins async user certificate session creation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] serverEndpoint
		* Endpoint of the server
		*
		* @param[in] optionalParameters
		* Session parameters (eg.,timeout, etc.,)
		*
		* @param[in] userCertificate
		* Reference to User certificate
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*
		*/
		Status_t BeginEstablishUserCertificateSession(
			uint32_t requestId,
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			IntrusivePtr_t<const IClientUserCertificate_t> userCertificate,
			IntrusivePtr_t<IEstablishSessionComplete_t> onComplete);

	};

	/** @} */

}

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_ST > 0))

#endif // _UACLIENT_T_H_
