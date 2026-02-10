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

#ifndef _ICLIENT_CONFIGURATION_T_H_
#define _ICLIENT_CONFIGURATION_T_H_

#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "allocatable_t.h"
#include "iref_count_t.h"
#include "opcua_message_security_mode_t.h"
#include "intrusive_list_t.h"
#include "opcua_user_identity_token_type_t.h"
//#include "isession_listener_t.h"

namespace uasdk
{

	class ITcpConnectionInitiator_t;
	class ClientCertificateValidationOptions_t;
	class ICertificatePrivateKeyPasswordProvider_t;
	class ICertificateRejectedListListener_t;
	class AppDescription_t;
  class IClientStateListener_t;

#if (UASDK_INCLUDE_SECURITY > 0)
	class ApplicationInstanceCertificate_t;
#endif

	/** \addtogroup grpServer
	 *@{*/

	 /*****************************************************************************/
	 /** \brief Client Configuration
	  *
	  * A class provides interface to the client configuration
	  *
	  */
	class IClientConfiguration_t : public IRefCount_t
	{
	public:
		/*****************************************************************************/
		/** \brief Get the Connection Timeout in Milliseconds
		 *
		 * @return
		 * Returns the Connection Timeout in Milliseconds
		 */
		virtual uint32_t TCPBinaryConnectionTimeoutInMs(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Connection Timeout in Milliseconds
		 *
		 * @param[in] value
		 * The Connection Timeout in Milliseconds to be set
		 */
		virtual void TCPBinaryConnectionTimeoutInMs(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Maximum TCP Binary Message Size
		 *
		 * @return
		 * Returns the maximum TCP Binary Message Size
		 */
		virtual uint32_t TCPBinaryMaxMessageSize(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Maximum TCP Binary Message Size
		 *
		 * @param[in] value
		 * The Maximum TCP Binary Message Size to be set
		 */
		virtual void TCPBinaryMaxMessageSize(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the  Maximum TCP Binary Message Chunk Size
		 *
		 * @return
		 * Returns the  Maximum TCP Binary Message Chunk Size
		 */
		virtual uint32_t TCPBinaryMaxMessageChunkSize(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the  Maximum TCP Binary Message Chunk Size
		 *
		 * @param[in] value
		 * The  Maximum TCP Binary Message Chunk Size to be set
		 */
		virtual void TCPBinaryMaxMessageChunkSize(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Maximum TCP Binary Message Chunk Count
		 *
		 * @return
		 * Returns the Maximum TCP Binary Message Chunk Count
		 */
		virtual uint32_t TCPBinaryMaxChunkCount(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Maximum TCP Binary Message Chunk Count
		 *
		 * @param[in] value
		 * The Maximum TCP Binary Message Chunk Count to be set
		 */
		virtual void TCPBinaryMaxChunkCount(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Default Channel life time in milliseconds
		*
		* @return
		* Returns the channel life time in milliseconds
		*/
		virtual uint32_t DefaultRequestedChannelLifetimeInMs(void) const = 0;

    /*****************************************************************************/
    /** \brief Set the Default Channel life time in milliseconds
    *
    * @param[in] value
    * The the channel life time in milliseconds
    */
    virtual void DefaultRequestedChannelLifetimeInMs(uint32_t value) = 0;

    /*****************************************************************************/
		/** \brief Get the Minimum Revised Channel Lifetime in Millisecond
		 *
		 * @return
		 * Returns the Minimum Revised Channel Lifetime in Millisecond
		 */
		virtual uint32_t SecureChannelMinRevisedChannelLifetimeInMs(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Minimum Revised Channel Lifetime in Millisecond
		 *
		 * @param[in] value
		 * The Minimum Revised Channel Lifetime in Millisecond to be set
		 */
		virtual void SecureChannelMinRevisedChannelLifetimeInMs(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Maximum Revised Channel Lifetime in Milliseconds
		 *
		 * @return
		 * Returns the Maximum Revised Channel Lifetime in Milliseconds
		 */
		virtual uint32_t SecureChannelMaxRevisedChannelLifetimeInMs(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Maximum Revised Channel Lifetime in Millisecond
		 *
		 * @param[in] value
		 * The Maximum Revised Channel Lifetime in Millisecond to be set
		 */
		virtual void SecureChannelMaxRevisedChannelLifetimeInMs(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Client cyclic rate in Millisecond
		 *
		 * @return
		 * Returns the Client cyclic rate in Millisecond
		 */
		virtual uint32_t ClientCyclicRateInMs(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Get the Client cyclic rate in Millisecond
		 *
		 * @param[in] value
		 * The Client cyclic rate in Millisecond to be set
		 */
		virtual void ClientCyclicRateInMs(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the default request timeout in Milliseconds
		*
    * This can be overridden on a per call basis by setting the request
    * timeoutHint to a non-zero value.
    *
		* @return
		* Returns the session timeout in Milliseconds
		*/
		virtual uint32_t DefaultRequestTimeoutInMs(void) const = 0;

    /*****************************************************************************/
    /** \brief Set the Default session timeout in milliseconds
    *
    * This can be overridden on a per call basis by setting the request
    * timeoutHint to a non-zero value.
    *
    * @param[in] value
    * The the request timeout in milliseconds
    */
    virtual void DefaultRequestTimeoutInMs(uint32_t value) = 0;

    /*****************************************************************************/
    /** \brief Get the default session timeout in Milliseconds
    *
    * @return
    * Returns the session timeout in Milliseconds
    */
    virtual uint32_t DefaultRequestedSessionTimeoutInMs(void) const = 0;

    /*****************************************************************************/
    /** \brief Set the Default session timeout in milliseconds
    *
    * @param[in] value
    * The the session timeout in milliseconds
    */
    virtual void DefaultRequestedSessionTimeoutInMs(uint32_t value) = 0;

    /*****************************************************************************/
		/** \brief Get the Minimum Revised Session Timeout in Millisecond
		 *
		 * @return
		 * Returns the Minimum Revised Session Timeout in Millisecond
		 */
		virtual uint32_t MinRevisedSessionTimeoutInMs(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Minimum Revised Session Timeout in Millisecond
		 *
		 * @param[in] value
		 * The Minimum Revised Session Timeout in Millisecond to be set
		 */
		virtual void MinRevisedSessionTimeoutInMs(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Maximum Revised Session Timeout in Millisecond
		 *
		 * @return
		 * Returns the Maximum Revised Session Timeout in Millisecond
		 */
		virtual uint32_t MaxRevisedSessionTimeoutInMs(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Maximum Revised Session Timeout in Millisecond
		 *
		 * @param[in] value
		 * The Maximum Revised Session Timeout in Millisecond to be set
		 */
		virtual void MaxRevisedSessionTimeoutInMs(uint32_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Application description
		*
		* @return
		* Returns the Application description. An intrusive
		* reference counting Boost-style smart pointer to the String_t. The caller
		* must test the pointer before dereferencing it.
		*/
		virtual IntrusivePtr_t<const AppDescription_t> ApplicationDescription(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Application description.
		*
		* @param[in] value
		* The Application description value to be set.
		*/
		virtual void ApplicationDescription(IntrusivePtr_t<const AppDescription_t> value) = 0;

		/*****************************************************************************/
		/** \brief Get the Security Certificate Directory Stores Path
		 *
		 * @return
		 * Returns the Security Certificate Directory Stores Path. An intrusive
		 * reference counting Boost-style smart pointer to the String_t. The caller
		 * must test the pointer before dereferencing it.
		 */
		virtual IntrusivePtr_t<const String_t> SecurityCertificateDirectoryStoresPath(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Security Certificate Directory Stores Path
		 *
		 * @param[in] value
		 * The Security Certificate Directory Stores Path to be set. An intrusive
		 * reference counting Boost-style smart pointer to the String_t.
		 */
		virtual void SecurityCertificateDirectoryStoresPath(IntrusivePtr_t<const String_t> value) = 0;

		/*****************************************************************************/
		/** \brief Get the Certificate Validation options
		*
		* @return
		* The Certificate Validation options.
		*/
		virtual ClientCertificateValidationOptions_t DefaultCertificateValidationOptions(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Certificate Validation options
		*
		* @param[in] value
		* The Certificate Validation options.
		*/
		virtual void DefaultCertificateValidationOptions(ClientCertificateValidationOptions_t value) = 0;

		/*****************************************************************************/
		/** \brief Get the Certificate Private Key Password Provider
		*
		* @return
		* An intrusive reference counting Boost-style smart pointer to the ICertificatePrivateKeyPasswordProvider_t.
		* The caller must test the pointer before dereferencing it.
		*/
		virtual IntrusivePtr_t<const ICertificatePrivateKeyPasswordProvider_t> CertificatePrivateKeyPasswordProvider(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Certificate Private Key Password Provider
		*
		* @param[in] value
		* The Certificate Validation options. An intrusive reference counting Boost-style
		* smart pointer to the ICertificatePrivateKeyPasswordProvider_t.
		*/
		virtual void CertificatePrivateKeyPasswordProvider(IntrusivePtr_t<const ICertificatePrivateKeyPasswordProvider_t> value) = 0;

		/*****************************************************************************/
		/** \brief Get the Certificate Rejected List Listener
		*
		* @return
		* An intrusive reference counting Boost-style smart pointer to the ICertificateRejectedListListener_t.
		* The caller must test the pointer before dereferencing it.
		*/
		virtual IntrusivePtr_t<const ICertificateRejectedListListener_t> CertificateRejectedListListener(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Certificate Rejected List Listener
		*
		* @param[in] value
		* The Certificate Validation options. An intrusive reference counting Boost-style
		* smart pointer to the ICertificateRejectedListListener_t.
		*/
		virtual void CertificateRejectedListListener(IntrusivePtr_t<const ICertificateRejectedListListener_t> value) = 0;

#if (UASDK_INCLUDE_SECURITY > 0)
		/*****************************************************************************/
		/** \brief Get the Get Application Instance Certificate
		*
		* @param[in] type
		* The UA Certificate types
		*
		* @param[in] group
		* The UA Certificate Group
		*
		* @param[out] result
		* On the successful completion the result holds the application instance
		* certificate which is an intrusive reference counting Boost-style
		* smart pointer to the ApplicationInstanceCertificate_t.
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t GetApplicationInstanceCertificate(
			UA_CertificateType_t type,
			UA_CertificateGroup_t group,
			IntrusivePtr_t<const ApplicationInstanceCertificate_t>& result) const = 0;

		/*****************************************************************************/
		/** \brief Get Application Instance Certificate
		 *
		 * @param[in] policy
		 * The Security Policy
		 *
		 * @param[out] result
		 * On the successful completion the result holds the application instance
		 * certificate which is an intrusive reference counting Boost-style
		 * smart pointer to the ApplicationInstanceCertificate_t.
		 *
		 * @return
		 * Returns the status of the operation
		 */
		virtual Status_t GetApplicationInstanceCertificate(
			SecurityPolicy_t policy,
			IntrusivePtr_t<const ApplicationInstanceCertificate_t>& result) const = 0;
#endif

		/*****************************************************************************/
		/** \brief Get the status of Application Instance Certificate creation for Security Policy NONE
		 *
		 * @return
		 * Enabled - GetApplicationInstanceCertificate with SecurityPolicyNone
		 * Disabled - if disabled the security policy NONE configuration dosen't return the certificate
		 */
		virtual bool SendApplicationInstanceCertificateForSecurityPolicyNone(void) const = 0;

		/*****************************************************************************/
		/** \brief Enable/Disable creation of Application Instance Certificate for Security Policy NONE
		 *
		 * @param[in] value
		 * Enable - If enabled returns the Application Instance certificate for security policy NONE
		 * Disable - If disabled the security policy NONE configuration dosen't return the certificate
		 */
		virtual void SendApplicationInstanceCertificateForSecurityPolicyNone(bool value) = 0;

		/*****************************************************************************/
		/** \brief Get the Tcp connection initiator
		 *
		 * @return
		 * Returns Tcp connection initiator. An intrusive
		 * reference counting Boost-style smart pointer to the String_t. The caller
		 * must test the pointer before dereferencing it.
		 */
		virtual IntrusivePtr_t<ITcpConnectionInitiator_t> TcpConnectionInitiator(void) const = 0;

		/*****************************************************************************/
		/** \brief Set the Tcp connection initiator
		 *
		 * @param[in] value
		 * The Tcp Connection initiator. An intrusive
		 * reference counting Boost-style smart pointer to the String_t. The caller
		 * must test the pointer before dereferencing it.
		 */
		virtual void TcpConnectionInitiator(IntrusivePtr_t<ITcpConnectionInitiator_t> value) = 0;

    /*****************************************************************************/
    /** \brief Get the Client state listener
    *
    * @return
    * Returns the Client state listener. An intrusive
    * reference counting Boost-style smart pointer to the String_t. The caller
    * must test the pointer before dereferencing it.
    */
    virtual IntrusivePtr_t<const IClientStateListener_t> ClientStateListener(void) const = 0;

    /*****************************************************************************/
    /** \brief Set the Client state listener
    *
    * @param[in] value
    * The Client state listener. An intrusive
    * reference counting Boost-style smart pointer to the String_t. The caller
    * must test the pointer before dereferencing it.
    */
    virtual void ClientStateListener(IntrusivePtr_t<const IClientStateListener_t> value) = 0;
};

	/** @} */

} // namespace uasdk

#endif  //(UASDK_INCLUDE_CLIENT > 0)

#endif // _ICLIENT_CONFIGURATION_T_H_
