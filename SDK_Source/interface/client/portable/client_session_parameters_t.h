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

#ifndef _CLIENT_SESSION_PARAMETERS_T_H_
#define _CLIENT_SESSION_PARAMETERS_T_H_

#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "opcua_string_t.h"
#include "opcua_array_ua_t.h"
#include "iref_count_t.h"
#include "allocatable_t.h"
#include "opcua_endpoint_description_t.h"
#include "iclient_channel_t.h"
#include "client_channel_parameters_t.h"

namespace uasdk
{

/** \addtogroup grpClient
*@{*/

/*****************************************************************************/
/** \brief Client Session Creation Parameters
*
* A class provides parameters to support session creation
*
*/
struct ClientSessionParameters_t : public IRefCount_t, public Allocatable_t
	{
    /*****************************************************************************/
    /** \brief channel parameter.
    */
    ClientChannelParameters_t channelParameters;

    /*****************************************************************************/
	  /** \brief Session timeout in seconds.
	  */
		uint32_t requestedSessionTimeoutInSecs;

		/*****************************************************************************/
		/** \brief Session name.
		*/
		String_t sessionName;

		/*****************************************************************************/
		/** \brief Array of supported local ids.
		*/
		ArrayUA_t<String_t> localeIds;

		/*****************************************************************************/
		/** \brief Array of Endpoint Descriptions.
		*/
		ArrayUA_t<EndpointDescription_t> serverEndpoints;

		/*****************************************************************************/
		/** \brief Channel reuse option.
		*/
		IntrusivePtr_t<IClientChannel_t> reuseChannel;

		ClientSessionParameters_t() :
			requestedSessionTimeoutInSecs(0)
		{}
	};
/** @} */
}

#endif  //(UASDK_INCLUDE_CLIENT > 0)

#endif // _CLIENT_SESSION_PARAMETERS_T_H_
