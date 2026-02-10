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

#ifndef _ICLIENTSERVICESETS_CALLBACKS_T_H_
#define _ICLIENTSERVICESETS_CALLBACKS_T_H_

#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "intrusive_ptr_t.h"
#include "opcua_uint32_t.h"
#include "iref_count_t.h"
#include "async_operation_t.h"

namespace uasdk
{
	//Forward class declaration
	class ActivateSessionResponse_t;
	class AddNodesResponse_t;
	class AddReferencesResponse_t;
	template<typename T> class ArrayRef_t;
	class BrowseNextResponse_t;
	class BrowseResponse_t;
	class CallResponse_t;
	class CancelResponse_t;
	class CloseSessionResponse_t;
	class CreateMonitoredItemsResponse_t;
	class CreateSessionResponse_t;
	class CreateSubscriptionResponse_t;
	class DeleteMonitoredItemsResponse_t;
	class DeleteNodesResponse_t;
	class DeleteReferencesResponse_t;
	class DeleteSubscriptionsResponse_t;
	class FindServersOnNetworkResponse_t;
	class FindServersResponse_t;
	class GetEndpointsResponse_t;
	class IClientSession_t;
	class IClientSubscription_t;
	class ModifyMonitoredItemsResponse_t;
	class ModifySubscriptionResponse_t;
	class MonitoredItemOperationResult_t;
	class PublishResponse_t;
	class QueryFirstResponse_t;
	class QueryNextResponse_t;
	class ReadResponse_t;
	class RegisterNodesResponse_t;
	class RegisterServer2Response_t;
	class RegisterServerResponse_t;
	class RepublishResponse_t;
	class SetMonitoringModeResponse_t;
	class SetPublishingModeResponse_t;
	class SetTriggeringResponse_t;
	class Status_t;
	class TransferSubscriptionsResponse_t;
	class TranslateBrowsePathsResponse_t;
	class UnregisterNodesResponse_t;
	class WriteResponse_t;
  class IClientChannel_t;

  #if (UASDK_INCLUDE_SUBSCRIPTIONS > 0)
	/** \addtogroup grpClient
	*@{*

  /*****************************************************************************/
  /** \brief Create Client Monitored Items Completion Callback Interface
   *
   * A callback interface used to notify the client application that the
   * creation monitored items is completed.
   */
	class ICreateClientMonitoredItemsComplete_t : public IRefCount_t
	{
	public:
		~ICreateClientMonitoredItemsComplete_t() {}

    /*****************************************************************************/
    /** \brief Create monitored items completed event notifier
    *
    * @param[in] requestId
    * Async callback identifier
    *
    * @param[out] status
    * Returns the status of the operation
    *
    * @param[out] items
    * Intrusive pointer to array of modified item results
    *
    */
		virtual void OnCompleted(uintptr_t requestId,
			Status_t status,
			IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > items) = 0;
	};

  /*****************************************************************************/
  /** \brief Modify Client Monitored Items Completion Callback Interface
   *
   * A callback interface used to notify the client application that the
   * modification is completed.
   */
	class IModifyClientMonitoredItemsComplete_t : public IRefCount_t
	{
	public:
		~IModifyClientMonitoredItemsComplete_t() {}

		/*****************************************************************************/
		/** \brief Modify monitored items completed event notifier
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[out] status
		* Returns the status of the operation
		*
		* @param[out] items
		* Intrusive pointer to array of modified item results
		*
		*/
		virtual void OnCompleted(uintptr_t requestId,
			Status_t status,
			IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > items) = 0;
	};

  /*****************************************************************************/
  /** \brief Set Monitoring Mode Completion Callback Interface
   *
   * A callback interface used to notify the client application that setting
   * monitoring mode is completed.
   */
	class ISetMonitoringModeComplete_t :public IRefCount_t
	{
	public:
		~ISetMonitoringModeComplete_t() {}

		/*****************************************************************************/
		/** \brief Set Monitoring Mode completed event notifier
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[out] status
		* Returns the status of the operation
		*
		* @param[out] items
		* Intrusive pointer to array of monitored item operation results
		*
		*/
		virtual void OnCompleted(uintptr_t requestId,
			Status_t status,
			IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > items) = 0;
	};
	/** @} */
#endif //UASDK_INCLUDE_SUBSCRIPTIONS > 0

#define ServiceSetOperationCompleteClass(className, responseType) \
  class className: public IRefCount_t \
  { \
  public:\
  virtual ~className(){}\
  virtual void OnCompleted(uintptr_t requestId, Status_t result, IntrusivePtr_t<responseType> response) = 0;\
};

  // Callbacks for Discovery Service Set
  ServiceSetOperationCompleteClass(IFindServersComplete_t, FindServersResponse_t)
    ServiceSetOperationCompleteClass(IGetEndpointsComplete_t, GetEndpointsResponse_t)

#if (UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES > 0)
    ServiceSetOperationCompleteClass(IFindServersOnNetworkComplete_t, FindServersOnNetworkResponse_t)
    ServiceSetOperationCompleteClass(IRegisterServerComplete_t, RegisterServerResponse_t)
    ServiceSetOperationCompleteClass(IRegisterServer2Complete_t, RegisterServer2Response_t)
#endif //UASDK_INCLUDE_ADDITIONAL_DISCOVERY_SERVICES

    // Callbacks for Session Service Set
    ServiceSetOperationCompleteClass(ICancelComplete_t, CancelResponse_t)
    ServiceSetOperationCompleteClass(IEstablishSessionComplete_t, IClientSession_t)
    ServiceSetOperationCompleteClass(ICloseSessionComplete_t, CloseSessionResponse_t)

    // Callbacks for Stack Channel
    ServiceSetOperationCompleteClass(IOpenChannelComplete_t, IClientChannel_t)

#if (UASDK_INCLUDE_NODE_MANAGEMENT_SERVICE_SET)
  /**
      Callbacks for NodeManagement Service Set
    */
  ServiceSetOperationCompleteClass(IAddNodesComplete_t, AddNodesResponse_t)
  ServiceSetOperationCompleteClass(IDeleteNodesComplete_t, DeleteNodesResponse_t)
  ServiceSetOperationCompleteClass(IAddReferencesComplete_t, AddReferencesResponse_t)
  ServiceSetOperationCompleteClass(IDeleteReferencesComplete_t, DeleteReferencesResponse_t)
#endif //UASDK_INCLUDE_NODE_MANAGEMENT_SERVICE_SET
  /**
      Callbacks for View Service Set
    */
  ServiceSetOperationCompleteClass(IBrowseComplete_t, BrowseResponse_t)
  ServiceSetOperationCompleteClass(IBrowseNextComplete_t, BrowseNextResponse_t)
  ServiceSetOperationCompleteClass(ITranslateBrowsePathsToNodeIdsComplete_t, TranslateBrowsePathsResponse_t)
  ServiceSetOperationCompleteClass(IRegisterNodesComplete_t, RegisterNodesResponse_t)
  ServiceSetOperationCompleteClass(IUnregisterNodesComplete_t, UnregisterNodesResponse_t)

#if (UASDK_INCLUDE_QUERY_SERVICE_SET > 0)
  /**
      Callbacks for Query Service Set
    */
  ServiceSetOperationCompleteClass(IQueryFirstComplete_t, QueryFirstResponse_t)
  ServiceSetOperationCompleteClass(IQueryNextComplete_t, QueryNextResponse_t)
#endif //UASDK_INCLUDE_QUERY_SERVICE_SET

  /**
    Callbacks for Attribute Service Set
    */
  ServiceSetOperationCompleteClass(IReadComplete_t, ReadResponse_t)  
  ServiceSetOperationCompleteClass(IWriteComplete_t, WriteResponse_t)

#if (UASDK_INCLUDE_HISTORY_SERVICE_SET > 0)
  //ServiceSetOperationCompleteClass(IHistoryReadComplete_t, HistoryReadResponse_t)
  //ServiceSetOperationCompleteClass(IHistoryUpdateComplete_t, HistoryUpdateResponse_t)
#endif //UASDK_INCLUDE_HISTORY_SERVICE_SET

#if (UASDK_INCLUDE_METHOD_SERVICE_SET  > 0)
  /**
    Callbacks for Method Service Set
    */
  ServiceSetOperationCompleteClass(ICallComplete_t, CallResponse_t)
#endif

#if (UASDK_INCLUDE_SUBSCRIPTIONS > 0)
  /**
    Callbacks for Subscription Service Set
    */
  ServiceSetOperationCompleteClass(IEstablishSubscriptionComplete_t, IClientSubscription_t)
  ServiceSetOperationCompleteClass(IModifySubscriptionComplete_t, ModifySubscriptionResponse_t)
  ServiceSetOperationCompleteClass(ISetPublishingModeComplete_t, SetPublishingModeResponse_t)
  ServiceSetOperationCompleteClass(IPublishComplete_t, PublishResponse_t)
  ServiceSetOperationCompleteClass(IRepublishComplete_t, RepublishResponse_t)  
  ServiceSetOperationCompleteClass(IDeleteSubscriptionsComplete_t, DeleteSubscriptionsResponse_t)

#if(UASDK_INCLUDE_TRANSFER_SUBSCRIPTIONS_SERVICE > 0)
  ServiceSetOperationCompleteClass(ITransferSubscriptionsComplete_t, TransferSubscriptionsResponse_t)
#endif //UASDK_INCLUDE_TRANSFER_SUBSCRIPTIONS_SERVICE

  /**
      Callbacks for MonitoredItem Service Set
  */
  ServiceSetOperationCompleteClass(ISetTriggeringComplete_t, SetTriggeringResponse_t)
  ServiceSetOperationCompleteClass(IDeleteMonitoredItemsComplete_t, DeleteMonitoredItemsResponse_t)
#endif //UASDK_INCLUDE_SUBSCRIPTIONS > 0
}

#endif  //(UASDK_INCLUDE_CLIENT > 0)

#endif // _ICLIENTSERVICESETS_CALLBACKS_T_H_
