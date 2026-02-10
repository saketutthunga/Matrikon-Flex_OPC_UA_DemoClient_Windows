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

#ifndef _ICLIENT_CORE_T_H_
#define _ICLIENT_CORE_T_H_


#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "intrusive_ptr_t.h"
#include "iref_count_t.h"

namespace uasdk
{

	class IOperationCompleteListener_t;
	class ITcpConnectionPlatform_t;
	class IThreadPool_t;
	class MessageSecurityMode_t;
	class UserTokenPolicy_t;
	class ICertificatePrivateKeyPasswordProvider_t;
	class ICertificateRejectedListListener_t;
	class ITimerProvider_t;
	class ILogListener_t;
	class CertificateGenerationParameters_t;
	class LogMessage_t;
	class TraceMessage_t;
	class String_t;
	class ByteString_t;
	class IClientConfiguration_t;
	class IResponseListener_t;
	class EndpointDescription_t;
	class Duration_t;

	class FindServersRequest_t;
	class FindServersResponse_t;
	class IFindServersComplete_t;
	class IClientSession_t;
	class IApplication_t;
	class GetEndpointsRequest_t;
	class GetEndpointsResponse_t;
	class IGetEndpointsComplete_t;
	class IClientUserCertificate_t;
	struct ClientSessionParameters_t;
	class IEstablishSessionComplete_t;
#if (UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES > 0)
	class RegisterServerRequest_t;
	class RegisterServerResponse_t;
	class IRegisterServerComplete_t;
#endif //UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES
  class IClientChannel_t;
  class IOpenChannelComplete_t;
  struct ClientChannelParameters_t;
  class ClientCertificateValidationOptions_t;
  class ServerCertificateValidationOptions_t;
	
	/** \addtogroup grpClient
	*@{*/

	/** \brief Client Core
	*
	* A class that integrate the Client core implementations.
	*
	*/
	class IClientCore_t : public IRefCount_t
	{
	public:
		virtual ~IClientCore_t();

		/*****************************************************************************/
		/** \brief Create the instance of the Client Core
		 *
		 * @param[out] result
		 * The result of the server creation status
		 *
		 * @return
		 * An intrusive reference counting Boost-style smart pointer to the IServerCore_t
		 * The caller must test the pointer before dereferencing it.
		 */
		static IntrusivePtr_t<IClientCore_t> Create(Status_t& result);

		/*****************************************************************************/
		/** \brief Create the Client Configuration
		 *
		 * @param[out] result
		 * The result of the operation
		 *
		 * @return
		 * An intrusive reference counting Boost-style smart pointer to the
		 * IClientConfiguration_t. The caller must test the pointer
		 * before dereferencing it.
		 */
		static IntrusivePtr_t<IClientConfiguration_t> CreateConfiguration(Status_t& result);

		/*****************************************************************************/
		/** \brief Create an allocator on the heap
		*
		* @param[in] buffer
		* pointer to buffer
		*
		* @param[in] bufferLengthInBytes
		* buffer length in Bytes
		*
		* @param[in] maxAllocationSizeInBytes
		* Maximum Allocation Size in Bytes
		*
		* @return
		* The result of the operation
		*/
		static Status_t CreateAllocator(uint8_t* buffer, uint32_t bufferLengthInBytes, uint32_t maxAllocationSizeInBytes);

		/*****************************************************************************/
		/** \brief Initialize the Client
		 *
		 * @param[in] configuration
		 * The Server configuration
		 *
		 * @param[in] threadPool
		 * The thread pool object to support multi threading
		 *
		 * @param[in] timerProvider
		 * The timer object to be used by the server.
		 *
		 * @param[in] onComplete
		 * On successful completion of the Initialize operation
		 * the call back method(OperationComplete) of * IOperationCompleteListener_t
		 * will be called
		 *
		 * @return
		 * Status of the Initialize operation.
		 */
		virtual Status_t Initialise(IntrusivePtr_t<IClientConfiguration_t> configuration,
			IntrusivePtr_t<IApplication_t> application,
			IntrusivePtr_t<IThreadPool_t> threadPool,
			IntrusivePtr_t<ITimerProvider_t> timerProvider,
			IntrusivePtr_t<IOperationCompleteListener_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Start the Client
		 *
		 * @param[in] onComplete
		 * On successful completion of the Start operation
		 * the call back method(OperationComplete) of * IOperationCompleteListener_t
		 * will be called
		 *
		 * @return
		 * Status of the Initialize operation.
		 */
		virtual Status_t Start(IntrusivePtr_t<IOperationCompleteListener_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Stop the Client
		 *
		 * @param[in] onComplete
		 * On successful completion of the Stop operation
		 * the call back method(OperationComplete) of * IOperationCompleteListener_t
		 * will be called
		 *
		 * @return
		 * Status of the Initialize operation.
		 */
		virtual Status_t Stop(IntrusivePtr_t<IOperationCompleteListener_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Shutdown the Client
		*
		* @return
		* Status of the Initialize operation.
		*/
		virtual Status_t Shutdown(void) = 0;

		/*****************************************************************************/
		/** \brief Get the Client Configuration
		 *
		 * @param[out] result
		 * The result of the get Server configuration status
		 *
		 * @return
		 * An intrusive reference counting Boost-style smart pointer to the
     * IClientConfiguration_t. The caller must test the pointer
		 * before dereferencing it.
		 */
		virtual IntrusivePtr_t<IClientConfiguration_t> GetConfiguration(Status_t& result) = 0;

    /*****************************************************************************/
    /** \brief Validate the application instance certificate based on the security policy
    *
    * @param[in] policy
    * The Security policy configuration
    *
    * @param[in] options
    * The validation options
    *
    * @return
    * Status of the operation.
    */
    virtual Status_t SecurityValidateApplicationInstanceCertificate(
      SecurityPolicy_t securityPolicy,
      ServerCertificateValidationOptions_t options) = 0;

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
      ByteString_t& rejectedCertificate) = 0;

    /*****************************************************************************/
    /** \brief Add a server certificate to the trust list
    *
    * @param[in] certificateDER
    * The certificate in DER format
    *
    * @param[in] completeCallback
    * The completion callback
    *
    * @return
    * Status of the operation.
    */
    virtual Status_t SecurityAddServerCertificateToTrustList(
      const ByteString_t& certificateDER,
      IntrusivePtr_t<IOperationCompleteListener_t> completeCallback) = 0;

    /*****************************************************************************/
		/** \brief Validate the application instance certificate based on the security policy
		 *
		 * @param[in] policy
		 * The Security policy configuration
		 *
     * @return
		 * Status of the operation.
		 */
		virtual Status_t SecurityValidateApplicationInstanceCertificate(
      SecurityPolicy_t securityPolicy) = 0;

		/*****************************************************************************/
		/** \brief Create the Self-signed application instance certificate
		 *
		 * @param[in] parameters
		 *  The Certificate Parameters
		 *
		 * @param[in] onComplete
		 * On successful completion of the operation the call back method(OperationComplete)
		 * of IOperationCompleteListener_t will be called
		 *
		 *
		 * @return
		 * Status of the operation.
		 */
		virtual Status_t SecurityCreateSelfSignedApplicationInstanceCertificate(
			IntrusivePtr_t<const CertificateGenerationParameters_t> parameters,
			IntrusivePtr_t<IOperationCompleteListener_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Refresh the certificate directory stores
		 *
		 * @param[in] group
		 * The certificate group
		 *
		 * @param[in] onComplete
		 * On successful completion of the Start operation
		 * the call back method(OperationComplete) of * IOperationCompleteListener_t
		 * will be called
		 *
		 * @return
		 * Status of the Initialize operation.
		 */
		virtual Status_t SecurityRefreshCertificateDirectoryStores(UA_CertificateGroup_t group,
			IntrusivePtr_t<IOperationCompleteListener_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Create the Certificate directory stores
		 *
		 * @param[in] onComplete
		 * On successful completion of the Start operation
		 * the call back method(OperationComplete) of * IOperationCompleteListener_t
		 * will be called
		 *
		 * @return
		 * Status of the operation.
		 */
		virtual Status_t SecurityCreateCertificateDirectoryStores(IntrusivePtr_t<IOperationCompleteListener_t> onComplete) = 0;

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
		*/
		virtual Status_t FindServers(
			const IntrusivePtr_t<FindServersRequest_t> request,
			IntrusivePtr_t<FindServersResponse_t>& response) = 0;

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
		*/
		virtual Status_t BeginFindServers(
			const IntrusivePtr_t<FindServersRequest_t> request,
			IntrusivePtr_t<IFindServersComplete_t>& onComplete) = 0;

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
		*/
		virtual Status_t GetEndpoints(
			const IntrusivePtr_t<GetEndpointsRequest_t> request,
			IntrusivePtr_t<GetEndpointsResponse_t>& response) = 0;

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
		*/
		virtual Status_t BeginGetEndpoints(
			const IntrusivePtr_t<GetEndpointsRequest_t> request,
			IntrusivePtr_t<IGetEndpointsComplete_t> onComplete) = 0;

#if (UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES > 0)
		/*****************************************************************************/
		/** \brief Register server
		*
    * @param[in] securityPolicy
    * Security Policy in which server should register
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
		*/
		virtual Status_t RegisterServer(
      const IntrusivePtr_t<const EndpointDescription_t> discoveryServerEndpoint,
			const IntrusivePtr_t<RegisterServerRequest_t> request,
			IntrusivePtr_t<RegisterServerResponse_t>& response) = 0;

		/*****************************************************************************/
		/** \brief Begins async register server operation
		*
    * @param[in] securityPolicy
    * Security Policy in which server should register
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
		*/
		virtual Status_t BeginRegisterServer(
      const IntrusivePtr_t<const EndpointDescription_t> discoveryServerEndpoint,
			const IntrusivePtr_t<RegisterServerRequest_t> request,
			IntrusivePtr_t<IRegisterServerComplete_t> onComplete) = 0;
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
    virtual Status_t OpenChannel(
      IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
      IntrusivePtr_t<const Ref_t<ClientChannelParameters_t> > optionalParameters,
      IntrusivePtr_t<IClientChannel_t>& channel) = 0;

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
		virtual Status_t BeginOpenChannel(
      uintptr_t requestId,
      IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
      IntrusivePtr_t<const Ref_t<ClientChannelParameters_t> > optionalParameters,
      IntrusivePtr_t<IOpenChannelComplete_t> onComplete) = 0;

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
    */
    virtual Status_t EstablishAnonymousSession(
      IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
      IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
      IntrusivePtr_t<IClientSession_t>& session) = 0;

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
    */
    virtual Status_t BeginEstablishAnonymousSession(
      uintptr_t requestId,
      IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
      IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
      IntrusivePtr_t<IEstablishSessionComplete_t> onComplete) = 0;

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
		*/
		virtual Status_t EstablishUsernamePasswordSession(
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			const String_t& username,
			const String_t& password,
			IntrusivePtr_t<IClientSession_t>& session) = 0;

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
		*/
		virtual Status_t BeginEstablishUsernamePasswordSession(
      uintptr_t requestId,
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			const String_t& username,
			const String_t& password,
			IntrusivePtr_t<IEstablishSessionComplete_t> onComplete) = 0;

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
		*/
		virtual Status_t EstablishUserCertificateSession(
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			IntrusivePtr_t<const IClientUserCertificate_t> userCertificate,
			IntrusivePtr_t<IClientSession_t>& session) = 0;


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
		*/
		virtual Status_t BeginEstablishUserCertificateSession(
      uintptr_t requestId,
			IntrusivePtr_t<const EndpointDescription_t> serverEndpoint,
			IntrusivePtr_t<const ClientSessionParameters_t> optionalParameters,
			IntrusivePtr_t<const IClientUserCertificate_t> userCertificate,
			IntrusivePtr_t<IEstablishSessionComplete_t> onComplete) = 0;

	};
	/** @} */
}

#endif  //(UASDK_INCLUDE_CLIENT > 0)

#endif // _ICLIENT_CORE_T_H_
