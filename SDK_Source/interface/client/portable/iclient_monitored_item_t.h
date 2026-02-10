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

#ifndef _ICLIENT_MONITORED_ITEM_T_H_
#define _ICLIENT_MONITORED_ITEM_T_H_ 

#include "uasdk_includes.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#include "iref_count_t.h"
#include "iclient_servicesets_callbacks_t.h"
#include "opcua_create_monitored_items_request_t.h"
#include "opcua_create_monitored_items_response_t.h"
#include "opcua_mon_item_modify_request_t.h"

namespace uasdk
{

	class Duration_t;
	class ExtensibleParameter_t;
	class DataChangeNotification_t;
	class EventNotifiEventNotificationList_t;
	class StatusChangeNotification_t;
	class IClientSubscription_t;

	/** \addtogroup grpClient
	*@{*/

  /*****************************************************************************/
  /** \brief Client Monitored Item Context
   *
   * An interface which could be implemented by end users so they could add their
   * customized data and pass them into the Client Monitored Item object.
   *
   */
	class IClientMonitoredItemContext_t : public IRefCount_t
	{
	public:
		~IClientMonitoredItemContext_t() {}
	};

  /*****************************************************************************/
  /** \brief Client Monitored Item
   *
   * A class encapsulates all monitored item's parameters.
   *
   */
	class IClientMonitoredItem_t : public IRefCount_t
	{
	public:
		~IClientMonitoredItem_t();

		/*****************************************************************************/
		/** \brief Get the owning subscription. Note: Do not retain.
		*
		* @return
		* Returns the owning subscription.
		*
		*/
		virtual IClientSubscription_t &Subscription() = 0;

		/*****************************************************************************/
		/** \brief Get the owning subscription. 
		* Note: Do not retain.
		*
		* @return
		* Returns the owning subscription.
		*
		*/
		virtual IClientSubscription_t const &Subscription() const = 0;

		/*****************************************************************************/
		/** \brief Gets the server assigned Monitored Item id.
		*
		* @return
		* Value of the server assigned Monitored Item id
		*
		*/
		virtual IntegerId_t const &MonitoredItemId() const = 0;

		/*****************************************************************************/
		/** \brief Gets the assigned Monitored Item from create request.
		* Note: Read-Only. Cannot be modified after creation.
		*
		* @return
		* Value of assigned Monitored Item
		*
		*/
		virtual ReadValueId_t const &Item() const = 0;

		/*****************************************************************************/
		/** \brief Gets the assigned Monitored Mode from create request.
		* Note: Read-Only. Cannot be modified after creation.
		*
		* @return
		* Value of assigned Monitored Mode
		*
		*/
		virtual MonitoringMode_t const &MonitoringMode() const = 0;

		/*****************************************************************************/
		/** \brief Gets the Client handle from create request.
		* Note: Read-Only. This is set and used by the SDK.
		*
		* @return
		* Value of assigned Client handle
		*
		*/
		virtual UInt32_t const &ClientHandle() const = 0;

		/*****************************************************************************/
		/** \brief Gets the Sampling interval from the Server.
		* Note: Read-Only. To modify use <tt>IClientSubscription_t::ModifyMonitoredItems</tt>
		*
		* @return
		* Value of assigned sampling interval
		*
		*/
		virtual Duration_t const &SamplingInterval() const = 0;

		/*****************************************************************************/
		/** \brief Gets the filter parameters from the create request.
		* Note: Read-Only. To modify use <tt>IClientSubscription_t::ModifyMonitoredItems</tt>
		*
		* @return
		* Value of assigned filter
		*
		*/
		virtual ExtensibleParameter_t const &Filter() const = 0;

		/*****************************************************************************/
		/** \brief Gets the queue size from the server.
		* Note: Read-Only. To modify use <tt>IClientSubscription_t::ModifyMonitoredItems</tt>
		*
		* @return
		* Value of assigned queue size
		*
		*/
		virtual Counter_t const &QueueSize() const = 0;

		/*****************************************************************************/
		/** \brief Get the set value of Discard Oldest from the create request.
		* Note: Read-Only. To modify use <tt>IClientSubscription_t::ModifyMonitoredItems</tt>
		*
		* @return
		* Boolean value of discard oldest state
		*
		*/
		virtual Boolean_t const &DiscardOldest() const = 0;

		/*****************************************************************************/
		/** \brief Get the filter result from server.
		* Note: Read-Only.
		*
		* @return
		* Value of filtered result
		*
		*/
		virtual ExtensibleParameter_t const &FilterResult() const = 0;

		/*****************************************************************************/
		/** \brief Get the handle for the context.
		* Note: Available for user-defined data. Derive from the interface and
		* use as desired. Never used by the SDK.
		*
		* @return
		* Intrusive pointer to Context Handle
		*
		*/
		virtual IntrusivePtr_t<IClientMonitoredItemContext_t> ContextHandle() const = 0;

		/*****************************************************************************/
		/** \brief Sets the handle for the context.
		* Note: Available for user-defined data. Derive from the interface and
		* use as desired. Never used by the SDK.
		*
		* @return
		* Returns the status of the operation
		*
		*/
		virtual Status_t ContextHandle(IntrusivePtr_t<IClientMonitoredItemContext_t> const &) = 0;

		/*****************************************************************************/
		/** \brief Creates and initializes a modify request with the current values set on the item.
		* Useful for populating <tt>ModifyMonitoredItemRequest_t</tt>
		*
		* Note: Do not modify the clientHandle member as this is used by the SDK.
		*
		* @return
		* Intrusive pointer to monitored item modify request
		*
		*/
		virtual IntrusivePtr_t<MonItemModifyRequest_t> CreateMonItemModifyRequest(Status_t &status) const = 0;

	};
	/** @} */
}

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#endif  //_ICLIENT_MONITORED_ITEM_T_H_
