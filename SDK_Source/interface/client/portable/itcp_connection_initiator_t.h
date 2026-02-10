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

#ifndef _TCP_CONNECTION_INITIATOR_T_H_
#define _TCP_CONNECTION_INITIATOR_T_H_

#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "iref_count_t.h"

namespace uasdk
{

	class ITcpConnectionCore_t;
	/** \addtogroup grpClient
	*@{*/

  /*****************************************************************************/
  /** \brief Tcp Connection Initiator
   *
   * A interface used to open a Tcp connection.
   * @remark It is internally used.
   */
	class ITcpConnectionInitiator_t : public IRefCount_t
	{
	public:
		virtual ~ITcpConnectionInitiator_t() {};

		/*****************************************************************************/
		/** \brief Establish connection
		*
		* @param[in] endpointUrl
		* Endpoint url to connect
		*
    * @param[in] timeoutInSecs
    * How long to wait for transport layer connection to succeed
    *
    * @param[out] connection
		* Returns the reference to established connection pointer
		*
		* @return
		* Returns the status of the operation
		*
		*/
		virtual Status_t Connect(
			const String_t& endpointUrl,
      uint32_t timeoutInSecs,
			IntrusivePtr_t<ITcpConnectionCore_t>& connection) = 0;
	};

	/** @} */

}

#endif  //(UASDK_INCLUDE_CLIENT > 0)
#endif // _TCP_CONNECTION_INITIATOR_T_H_
