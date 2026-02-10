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

#ifndef _CLIENT_CHANNEL_PARAMETERS_T_
#define _CLIENT_CHANNEL_PARAMETERS_T_

#include "uasdk_includes.h"
#include "opcua_string_t.h"
#include "opcua_array_ua_t.h"
#include "iref_count_t.h"
#include "allocatable_t.h"
#include "opcua_endpoint_description_t.h"
#include "iclient_channel_t.h"
#include "certificate_validation_options_t.h"

#if (UASDK_INCLUDE_CLIENT > 0)

namespace uasdk
{

/** \addtogroup grpClient
*@{*/

/*****************************************************************************/
/** \brief CLient Channel creation parameters
*
* A class provides parameters to support channel creation
*
*/
struct ClientChannelParameters_t : public Allocatable_t
	{
		/*****************************************************************************/
		/** \brief Url endpoint of the server.
		*/
		String_t endpointUrl;

    /*****************************************************************************/
    /** \brief How long to wait for transport layer connection to succeed.
    */
    uint32_t connectTimeoutInSecs;

    /*****************************************************************************/
		/** \brief Channel life-time in seconds.
		*/
		uint32_t requestedChannelLifetimeInSecs;

		/*****************************************************************************/
		/** \brief Mandatory trust server info.
		* Checks trust list if false.
		*/
		bool trustServerTemporarily;

    /*****************************************************************************/
    /** \brief Validation options
    * Override default certificate validation options.
    */
    IntrusivePtr_t<Ref_t<ClientCertificateValidationOptions_t> > validationOptions;

    ClientChannelParameters_t() :
      connectTimeoutInSecs(5),
			requestedChannelLifetimeInSecs(0),
			trustServerTemporarily(false)
		{}

    Status_t CopyFrom(const ClientChannelParameters_t& source)
    {
      Status_t status = endpointUrl.CopyFrom(source.endpointUrl);
      if (status.IsBad())
      {
        return status;
      }
      requestedChannelLifetimeInSecs = source.requestedChannelLifetimeInSecs;
      trustServerTemporarily = source.trustServerTemporarily;
      validationOptions = source.validationOptions;
      return status;
    }

	};
/** @} */
}

#endif
#endif // _CLIENT_CHANNEL_PARAMETERS_T_
