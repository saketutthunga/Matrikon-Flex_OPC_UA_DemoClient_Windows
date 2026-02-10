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

#ifndef _ICLIENT_STATE_LISTENER_T_
#define _ICLIENT_STATE_LISTENER_T_

#include "uasdk_includes.h"
#include "opcua_server_state_t.h"
#include "iref_count_t.h"

#if (UASDK_INCLUDE_CLIENT > 0)
namespace uasdk
{

/** \addtogroup grpClient
 *@{*/

/*****************************************************************************/
/** \brief Server State Listener
 *
 * A class provides interface to detect the client state changes
 *
 */
class IClientStateListener_t : public IRefCount_t
{
public:
  virtual ~IClientStateListener_t() {};

  /*****************************************************************************/
  /** An unhandled error occurred
  *
  *  This function is called when an error occurs internally in the client
  *  which is not handled. This should be logged by the application.
  *  If an OpcUa_BadOutOfMemory error occurs the client should be terminated
  *  and recreated.
  *
  * @param[in] errorCode
  * The unhandled error
  */
  virtual void UnhandledError(Status_t errorCode) const = 0;

};

/** @} */

}

#endif //#if (UASDK_INCLUDE_CLIENT > 0)
#endif // _ICLIENT_STATE_LISTENER_T_
