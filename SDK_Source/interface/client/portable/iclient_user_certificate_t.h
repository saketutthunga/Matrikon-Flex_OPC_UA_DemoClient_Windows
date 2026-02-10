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

#ifndef _ICLIENT_USER_CERTIFICATE_T_H_
#define _ICLIENT_USER_CERTIFICATE_T_H_

#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "iref_count_t.h"

namespace uasdk
{

/** \addtogroup grpClient
*@{*/

/*****************************************************************************/
/** \brief Client User Certificate Interface
*
* A class provides interface to support user certificate based authentication
*
*/
class IClientUserCertificate_t : public IRefCount_t
	{
	public:
		virtual ~IClientUserCertificate_t() {}

		/*****************************************************************************/
		/** \brief Gets the DER encoded certificate.
		*
		* @param[out] certificateDER
		* The certificate in DER format
		*
		* @return
		* Returns the result of the operation
		*
		*/
		virtual Status_t GetCertificateDER(ByteString_t& certificateDER) const = 0;

    /*****************************************************************************/
		/** \brief Requests signing of the provided data.
		*
		* @param[in] digestType
		* The digest type to use
		*
    * @param[in] dataToSign
    * The data to sign
    *
    * @param[out] signature
    * The signature
    *
    * @return
		* Returns the result of the operation
		*
		*/
		virtual Status_t SignData(
      UA_Digest_t digestType,
      const ByteString_t& dataToSign,
      ByteString_t& signature) const = 0;


  };
/** @} */
}

#endif  //(UASDK_INCLUDE_CLIENT > 0)
#endif // _ICLIENT_USER_CERTIFICATE_T_H_
