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

#ifndef _ICLIENT_SUBSCRIPTION_T_H_
#define _ICLIENT_SUBSCRIPTION_T_H_

#include "uasdk_includes.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#include "iref_count_t.h"
#include "iclient_servicesets_callbacks_t.h"
#include "opcua_array_ua_t.h"
#include "opcua_data_change_filter_t.h"
#include "opcua_boolean_t.h"
#include "opcua_duration_t.h"
#include "opcua_read_value_id_t.h"
#include "opcua_uint32_t.h"
#include "opcua_timestamps_to_return_t.h"
#include "monitored_item_operation_result_t.h"
#include "iiterator_t.h"

#ifdef _MSC_VER
#if _MSC_VER > 1800
#define DELETED  =delete
#else
#define DELETED
#endif
#else
#define DELETED
#endif

namespace uasdk
{

	class ModifyMonitoredItemsRequest_t;
	class CreateMonitoredItemsRequest_t;
	class ModifySubscriptionRequest_t;
	class DataChangeNotification_t;
	class StatusChangeNotification_t;
	class EventNotificationList_t;
	class EventFilter_t;
	class AggregateFilter_t;
	class TimestampsToReturn_t;
	class ModifySubscriptionResponse_t;
	class MonitoredItemOperationResult_t;
	class SetMonitoringModeRequest_t;
	class SetTriggeringRequest_t;
	class SetTriggeringResponse_t;
	class DeleteMonitoredItemsRequest_t;
	class DeleteMonitoredItemsResponse_t;

	class IClientSession_t;
  //class IClientSubscription_t;
	class IClientMonitoredItem_t;
	class IModifySubscriptionComplete_t;
	
	/** \addtogroup grpClient
	*@{*/

  /** \brief Client Subscription
   *
   * A class represents a subscription which monitors a set of monitored items for
   * notifications. It provides the service sets about managing subscription and
   * monitored items.
   */
class IClientSubscription_t : public IRefCount_t
{
public:

		virtual ~IClientSubscription_t() {}

		/*****************************************************************************/
		/** \brief Gets the server assigned subscription id.
		*
		* @return
		* Value of the server assigned subscription id
		*
		*/
		virtual IntegerId_t SubscriptionId() const = 0;

		/*****************************************************************************/
		/** \brief Get the owning session. Note: Do not retain.
		*
		* @return
		* Returns the owning session.
		*
		*/
		virtual IClientSession_t &Session() = 0;

		/*****************************************************************************/
		/** \brief Get the owning session. Note: Do not retain.
		*
		* @return
		* Returns the owning session.
		*
		*/
		virtual IClientSession_t const &Session() const = 0;

    /*****************************************************************************/
    /** \brief Find a monitored item by its ID.
    *
    * @param[in] monitoredItemId The ID of a monitored item which is assigned by Server.
    * @param[out] status The status to indicate if the operation is done successfully or not.
    * @return
    * Returns the found monitored item.
    *
    */
		virtual IntrusivePtr_t<IClientMonitoredItem_t> FindMonitoredItemById(IntegerId_t const &monitoredItemId, Status_t &status) = 0;

    /*****************************************************************************/
    /** \brief Find a monitored item by its handle.
    *
    * @param[in] clientHandle The ID of a monitored item which is assigned by Client.
    * @param[out] status The status to indicate if the operation is done successfully or not.
    * @return
    * Returns the found monitored item.
    *
    */
		virtual IntrusivePtr_t<IClientMonitoredItem_t> FindMonitoredItemByClientHandle(UInt32_t const &clientHandle, Status_t &status) = 0;

    /*****************************************************************************/
    /** \brief Get an iterator of monitored item collection in the subscription.
    *
    * @param[out] status The status to indicate if the operation is done successfully or not.
    * @return
    * Returns the iterator to access all managed monitored item.
    *
    */
		virtual IntrusivePtr_t<const IIterator_t<IClientMonitoredItem_t> > MonitoredItems(Status_t &status) const = 0;

    /*****************************************************************************/
    /** \brief Get the count of monitored item collection in the subscription.
    * @return
    * Returns the count.
    *
    */
		virtual uint32_t MonitoredItemCount() const = 0;


		/*****************************************************************************/
		/** \brief Initializes a modify request with current value along with subscription id
		* Note: Useful for (Begin)Modify()
		*
		* @param[in] onClientNotification
		* Reference to data change notification
		*
		* @param [out] status
		* Returns the status of the operation
		*
		*
		*/
		virtual IntrusivePtr_t<ModifySubscriptionRequest_t> CreateModifySubscriptionRequest(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get the Publishing interval.
		*		
		* @param [out] status
		* Returns the status of the operation
		*
		* @return
		* Returns the Publishing interval.
		*
		*/
		virtual Duration_t PublishingInterval(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get the Lifetime count.
		*
		* @param [out] status
		* Returns the status of the operation
		*
		* @return
		* Returns the Lifetime count.
		*
		*/
		virtual Counter_t LifetimeCount(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get Max keep alive count.
		*
		* @param [out] status
		* Returns the status of the operation
		*
		* @return
		* Returns the Max keep alive count.
		*
		*/
		virtual Counter_t MaxKeepAliveCount(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get the Max notifications per publish.
		*
		* @param [out] status
		* Returns the status of the operation
		*
		* @return
		* Returns the Max notifications per publish.
		*
		*/
		virtual Counter_t MaxNotificationsPerPublish(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get the Priority.
		*
		* @param [out] status
		* Returns the status of the operation
		*
		* @return
		* Returns the Priority.
		*
		*/
		virtual Byte_t Priority(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get the value of publishing enabled or not.
		* To set the value use SetPublishingMode.
		*
		* @param [out] status
		* Returns the status of the operation
		*
		* @return
		* Returns the value of publishing enabled state.
		*
		*/
		virtual Boolean_t PublishingEnabled(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Begins async modify subscription service call
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* The modify subscription request. All header fields and the subscriptionId
		* member will be set by this method for the caller. Use the
		* CreateModifySubscriptionRequest convenience method to create a modify
		* request initialised with the current state of the subscriptions.
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginModify(uintptr_t requestId,
			IntrusivePtr_t<ModifySubscriptionRequest_t> request,
			IntrusivePtr_t<IModifySubscriptionComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Synchronous modify subscription service call.
		*
		* @param[in] request
		* The modify subscription request. All header fields and the subscriptionId
		* member will be set by this method for the caller. Use the
		* CreateModifySubscriptionRequest convenience method to create a modify
		* request initialised with the current state of the subscriptions.
		*
		* @param[out] response
		* The response from the server.
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Modify(IntrusivePtr_t<ModifySubscriptionRequest_t> request,
			IntrusivePtr_t<ModifySubscriptionResponse_t> &response) = 0;


		/*****************************************************************************/
		/** \brief Begins async create monitor items
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* Reference to Create Monitored Items request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginCreateMonitoredItems(
			uintptr_t requestId,
			IntrusivePtr_t<CreateMonitoredItemsRequest_t> request,
			IntrusivePtr_t<ICreateClientMonitoredItemsComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Create monitored items
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* Reference to Create Monitored Items request
		*
		* @param[out] items
		* Created monitored items
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t CreateMonitoredItems(
			IntrusivePtr_t<CreateMonitoredItemsRequest_t> request,
			IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > &items) = 0;

		/*****************************************************************************/
		/** \brief Begins async modification of monitored items.
		*
		* The response is returned to the caller, and changes are reflected
		* in the corresponding IClientMonitoredItem_t instances before the
		* method returns.
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* Reference to Modify Monitored Items request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginModifyMonitoredItems(
			uintptr_t requestId,
			IntrusivePtr_t<ModifyMonitoredItemsRequest_t> request,
			IntrusivePtr_t<IModifyClientMonitoredItemsComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Modify monitored items
		* The response is returned to the caller, and changes are reflected
		* in the corresponding IClientMonitoredItem_t instances before the
		* method returns.
		*
		* @param [in] request
		* Reference to Modify Monitored Items request
		*
		* @param[out] items
		* Modified monitored items
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t ModifyMonitoredItems(
			IntrusivePtr_t<ModifyMonitoredItemsRequest_t> request,
			IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > &items) = 0;

		/*****************************************************************************/
		/** \brief Set monitoring node
		*
		* @param [in] request
		* Reference to Monitored Items request
		*
		* @param[out] items
		* Array of set monitored items operation
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t SetMonitoringMode(
			IntrusivePtr_t<SetMonitoringModeRequest_t> request,
			IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > &items) = 0;

		/*****************************************************************************/
		/** \brief Begins async setup of monitoring mode
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* Reference to Set Monitoring Mode request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginSetMonitoringMode(
			uintptr_t requestId,
			IntrusivePtr_t<SetMonitoringModeRequest_t> request,
			IntrusivePtr_t<ISetMonitoringModeComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Sets triggering operation
		*
		* @param[in] request
		* Reference to set triggering request
		*
		* @param[in] response
		* Result of set triggering response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t SetTriggering(
			IntrusivePtr_t<SetTriggeringRequest_t> request,
			IntrusivePtr_t<SetTriggeringResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async setup of triggering
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* Reference to Set Triggering request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginSetTriggering(
			uintptr_t requestId,
			IntrusivePtr_t<SetTriggeringRequest_t> request,
			IntrusivePtr_t<ISetTriggeringComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Sets delete monitored items operation
		*
		* @param[in] request
		* Reference to delete monitored items request
		*
		* @param[in] response
		* Result of delete monitored item response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t DeleteMonitoredItems(
			IntrusivePtr_t<DeleteMonitoredItemsRequest_t> request,
			IntrusivePtr_t<DeleteMonitoredItemsResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async delete of monitored items
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [in] request
		* Reference to Delete monitored items request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginDeleteMonitoredItems(
			uintptr_t requestId,
			IntrusivePtr_t<DeleteMonitoredItemsRequest_t> request,
			IntrusivePtr_t<IDeleteMonitoredItemsComplete_t> onComplete) = 0;

	};
	/** @} */
}

#endif  //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#endif  // _ICLIENT_SUBSCRIPTION_T_H_
