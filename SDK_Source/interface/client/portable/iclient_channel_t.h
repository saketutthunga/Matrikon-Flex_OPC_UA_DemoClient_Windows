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

#ifndef _ICLIENT_CHANNEL_T_H_
#define _ICLIENT_CHANNEL_T_H_

#include "uasdk_includes.h"
#include "iref_count_t.h"
#include "opcua_node_id_t.h"
#include "opcua_message_security_mode_t.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "iref_count_t.h"

namespace uasdk
{
/** \addtogroup grpClient
*@{*/

/*****************************************************************************/
/** \brief Client Channel
*
* A class represents a client channel which is a communication channel that ensures
* the confidentiality and integrity of all messages exchanged with the Server. A
* client channel could be owned by a client session or shared by multiple client
* sessions.
*
*/
class IClientChannel_t: public IRefCount_t
{
public:
  class IChannelListener_t : public IRefCount_t
  {
  public:
    virtual ~IChannelListener_t() {}

    virtual void ChannelInterrupted(IntrusivePtr_t<IClientChannel_t> channel, Status_t status) = 0;

    virtual void ChannelReconnected(IntrusivePtr_t<IClientChannel_t> channel) = 0;

    virtual void ChannelClosed(IntrusivePtr_t<IClientChannel_t> channel, Status_t status) = 0;
  };

  virtual ~IClientChannel_t() {}

  /*****************************************************************************/
  /** \brief Get the Channel Id
  *
  * @return
  * Returns the Channel Id. An intrusive
  * reference counting Boost-style smart pointer to the NodeId_t. The caller
  * must test the pointer before dereferencing it.
  */
  virtual IntrusivePtr_t<const NodeId_t> ChannelId(void) const = 0;

  /*****************************************************************************/
  /** \brief Channel Security Policy
  *
  * @return
  * The security policy of the channel
  */
  virtual SecurityPolicy_t SecurityPolicy(void) const = 0;

  /*****************************************************************************/
  /** \brief Channel Security Mode
  *
  * @return
  * The message security mode of the channel
  */
  virtual MessageSecurityMode_t::Enum_t SecurityMode(void) const = 0;

  /*****************************************************************************/
  /** \brief Get the channel listener
  *
  * @return
  * The channel listener. An intrusive
  * reference counting Boost-style smart pointer to the IChannelListener_t.
  * The caller must test the pointer before dereferencing it.
  */
  virtual IntrusivePtr_t<IChannelListener_t> ChannelListener(void) const = 0;

  /*****************************************************************************/
  /** \brief Set the channel listener
  *
  * @param[in] listener
  * The channel listener
  */
  virtual void ChannelListener(IntrusivePtr_t<IChannelListener_t> listener) = 0;

  /*****************************************************************************/
  /** \brief Close the channel
  *
  * @return
  * The result of the operation
  */
  virtual Status_t Close(void) = 0;

  };
/** @} */
}

#endif  //(UASDK_INCLUDE_CLIENT > 0)

#endif // _ICLIENT_CHANNEL_T_H_
