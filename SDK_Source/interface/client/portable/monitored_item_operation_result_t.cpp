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

#include "uasdk_includes.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#include "monitored_item_operation_result_t.h"

namespace uasdk
{

MonitoredItemOperationResult_t::MonitoredItemOperationResult_t():
  status_(OpcUa_BadUnexpectedError),
  item_(0)
{

}

void MonitoredItemOperationResult_t::Initialise(Status_t const &status, IntrusivePtr_t<IClientMonitoredItem_t> const &item)
{
  status_ = status;
  item_ = item;
}

MonitoredItemOperationResult_t::~MonitoredItemOperationResult_t()
{
  item_.reset();
}

Status_t MonitoredItemOperationResult_t::Status() const
{ 
  return status_;
}

IntrusivePtr_t<IClientMonitoredItem_t> MonitoredItemOperationResult_t::Item() const
{ 
  return item_;
}

}

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))
