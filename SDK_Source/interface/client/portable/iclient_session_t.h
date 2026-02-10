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

#ifndef _ICLIENT_SESSION_T_H_
#define _ICLIENT_SESSION_T_H_

#include "uasdk_includes.h"

#if (UASDK_INCLUDE_CLIENT > 0)

#include "iref_count_t.h"
#include "iclient_servicesets_callbacks_t.h"

#if (UASDK_INCLUDE_SUBSCRIPTIONS > 0)

#include "iclient_subscription_t.h"
#include "opcua_create_subscription_request_t.h"
#include "opcua_transfer_subscriptions_request_t.h"
#include "opcua_publish_request_t.h"
#include "opcua_publish_response_t.h"
#include "opcua_republish_request_t.h"
#include "opcua_republish_response_t.h"

#endif  //(UASDK_INCLUDE_SUBSCRIPTIONS > 0)

namespace uasdk
{

	class BrowseNextRequest_t;
	class BrowseRequest_t;
	class CallRequest_t;
	class CancelRequest_t;
	class CloseSessionRequest_t;

	class ReadRequest_t;
	class RegisterNodesRequest_t;	
	class TranslateBrowsePathsRequest_t;
	class UnregisterNodesRequest_t;
	class WriteRequest_t;

  class IClientChannel_t;

#if (UASDK_INCLUDE_SUBSCRIPTIONS > 0)
  class SetPublishingModeRequest_t;
  class DeleteSubscriptionsRequest_t;
	class IEstablishSubscriptionComplete_t;
#endif

#if (UASDK_INCLUDE_SUBSCRIPTIONS > 0 && UASDK_INCLUDE_TRANSFER_SUBSCRIPTIONS_SERVICE > 0)
  class TransferSubscriptionsRequest_t;
#endif
	/** \addtogroup grpClient
	*@{*

  /*****************************************************************************/
  /** \brief Client Session
   *
   * A class represents a connection between UA Client Application and UA Server Application and
   * provides the most service sets of a UA Client.
   *
   */
	class IClientSession_t : public IRefCount_t
	{
	public:
    class ISessionListener_t : public IRefCount_t
    {
    public:
      virtual ~ISessionListener_t() {}

      virtual void SessionClosed(IntrusivePtr_t<IClientSession_t> session, Status_t status) = 0;
    };

		virtual ~IClientSession_t() {}

		/*****************************************************************************/
		/** \brief Get the Session Id
		*
		* @return
		* Returns the Session Id. An intrusive
		* reference counting Boost-style smart pointer to the String_t. The caller
		* must test the pointer before dereferencing it.
		*/
		virtual IntrusivePtr_t<const NodeId_t> SessionId(void) const = 0;

    /*****************************************************************************/
    /** \brief Get the underlying channel
    *
    * @return
    * Returns the underlying channel. An intrusive
    * reference counting Boost-style smart pointer to the IClientChannel_t. The caller
    * must test the pointer before dereferencing it.
    */
    virtual IntrusivePtr_t<IClientChannel_t> Channel(void) const = 0;

    /*****************************************************************************/
    /** \brief Get the Session listener
    *
    * @return
    * The session listener. An intrusive
    * reference counting Boost-style smart pointer to the ISessionListener_t.
    * The caller must test the pointer before dereferencing it.
    */
    virtual IntrusivePtr_t<IClientSession_t::ISessionListener_t> SessionListener(void) const = 0;

    /*****************************************************************************/
    /** \brief Set the Session listener
    *
    * @param[in] listener
    * The session listener
    */
    virtual void SessionListener(IntrusivePtr_t<IClientSession_t::ISessionListener_t> listener) = 0;

    /*****************************************************************************/
    /** \brief Begins Activate session with new channel
    *
    * @param[in] requestId
    * Async callback identifier
    *
    * @param[in] channel
    * Reference to new channel
    *
    * @param[in] onComplete
    * Reference to Callback function when operation is complete
    *
    * @return
    * Returns the status of the operation
    */
    virtual Status_t BeginActivate(
      uintptr_t requestId,
      IntrusivePtr_t<IClientChannel_t> channel,
      IntrusivePtr_t<IEstablishSessionComplete_t> onComplete) = 0;

    /*****************************************************************************/
    /** \brief Activate session with new channel
    *
    * @param[in] channel
    * Reference to new channel
    *
    * @return
    * Returns the status of the operation
    */
    virtual Status_t Activate(IntrusivePtr_t<IClientChannel_t> channel) = 0;

    /*****************************************************************************/
    /** \brief Begins async close operation
    *
    * @param[in] requestId
    * Async callback identifier
    *
    * @param[in] deleteSubscriptions
    * Delete the subscriptions
    *
    * @param[in] closeChannel
    * Close the underlying channel
    *
    * @param[in] onComplete
    * Reference to Callback function when operation is complete
    *
    * @return
    * Returns the status of the operation
    */
    virtual Status_t BeginClose(
      uintptr_t requestId,
      bool deleteSubscriptions,
      bool closeChannel,
      IntrusivePtr_t<ICloseSessionComplete_t> onComplete) = 0;

    /*****************************************************************************/
		/** \brief Close the session and the underlying channel
		*
		* @param[in] deleteSubscriptions
		* Delete the subscriptions
    *
    * @return
    * Returns the status of the operation
    */
		virtual Status_t Close(bool deleteSubscriptions) = 0;

    /*****************************************************************************/
    /** \brief Close the session
    *
    * @param[in] deleteSubscriptions
    * Delete the subscriptions
    *
    * @param[in] closeChannel
    * Close the underlying channel
    *
    * @return
    * Returns the status of the operation
    */
    virtual Status_t Close(bool deleteSubscriptions, bool closeChannel) = 0;

    /*****************************************************************************/
		/** \brief Begins async cancel operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Cancel request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginCancel(
			uintptr_t requestId,
			IntrusivePtr_t<CancelRequest_t> request,
			IntrusivePtr_t<ICancelComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Cancels session operation
		*
		* @param[in] request
		* Reference to Cancel request
		*
		* @param[in] response
		* Result of Cancel response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Cancel(
			IntrusivePtr_t<CancelRequest_t> request,
			IntrusivePtr_t<CancelResponse_t> &response) = 0;

		/* View Service Set */

		/*****************************************************************************/
		/** \brief Begins async Browse operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Browse request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginBrowse(uintptr_t requestId,
			IntrusivePtr_t<BrowseRequest_t> request,
			IntrusivePtr_t<IBrowseComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Browse operation
		*
		* @param[in] request
		* Reference to Browse request
		*
		* @param[in] response
		* Result of Browse response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Browse(IntrusivePtr_t<BrowseRequest_t> request,
			IntrusivePtr_t<BrowseResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async Browse next operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Browse request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginBrowseNext(uintptr_t requestId,
			IntrusivePtr_t<BrowseNextRequest_t> request,
			IntrusivePtr_t<IBrowseNextComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Cancels operation
		*
		* @param[in] request
		* Reference to Cancel request
		*
		* @param[in] response
		* Result of Cancel response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BrowseNext(IntrusivePtr_t<BrowseNextRequest_t> request,
			IntrusivePtr_t<BrowseNextResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async translate browse paths to node ids operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to TranslateBrowsePaths request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginTranslatBrowsePathsToNodeIds(uintptr_t requestId,
			IntrusivePtr_t<TranslateBrowsePathsRequest_t> request,
			IntrusivePtr_t<ITranslateBrowsePathsToNodeIdsComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Translates given paths to node ids operation
		*
		* @param[in] request
		* Reference to TranslateBrowsePath request
		*
		* @param[in] response
		* Result of TranslateBrowsePath response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t TranslatBrowsePathsToNodeIds(IntrusivePtr_t<TranslateBrowsePathsRequest_t> request,
			IntrusivePtr_t<TranslateBrowsePathsResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async register nodes operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to RegisterNodes request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginRegisterNodes(uintptr_t requestId,
			IntrusivePtr_t<RegisterNodesRequest_t> request,
			IntrusivePtr_t<IRegisterNodesComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Register nodes operation
		*
		* @param[in] request
		* Reference to RegisterNodes request
		*
		* @param[in] response
		* Result of RegisterNodes response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t RegisterNodes(IntrusivePtr_t<RegisterNodesRequest_t> request,
			IntrusivePtr_t<RegisterNodesResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async unregister node operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to UnregisterNodes request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginUnregisterNodes(uintptr_t requestId,
			IntrusivePtr_t<UnregisterNodesRequest_t> request,
			IntrusivePtr_t<IUnregisterNodesComplete_t> completeCallback) = 0;

		/*****************************************************************************/
		/** \brief Unregister nodes operation
		*
		* @param[in] request
		* Reference to UnregisterNodes request
		*
		* @param[in] response
		* Result of Cancel response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t UnregisterNodes(IntrusivePtr_t<UnregisterNodesRequest_t> request,
			IntrusivePtr_t<UnregisterNodesResponse_t> &response) = 0;

		/**
		 Attribute Service Set
		 */

		 /*****************************************************************************/
		 /** \brief Read operation
		 *
		 * @param[in] request
		 * Reference to Read request
		 *
		 * @param[in] response
		 * Result of Read response
		 *
		 * @return
		 * Returns the status of the operation
		 */
		virtual Status_t Read(const IntrusivePtr_t<ReadRequest_t> request, IntrusivePtr_t<ReadResponse_t>& response) = 0;

		/*****************************************************************************/
		/** \brief Begins async read operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Read request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginRead(uintptr_t requestId,
			IntrusivePtr_t<ReadRequest_t> request,
			IntrusivePtr_t<IReadComplete_t> completeCallback) = 0;

    // History - Not support now.

		/*****************************************************************************/
		/** \brief Begins async write operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Write request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginWrite(uintptr_t requestId,
			IntrusivePtr_t<WriteRequest_t> request,
			IntrusivePtr_t<IWriteComplete_t> completeCallback) = 0;

		/*****************************************************************************/
		/** \brief Write operation
		*
		* @param[in] request
		* Reference to Write request
		*
		* @param[in] response
		* Result of Write response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Write(IntrusivePtr_t<WriteRequest_t> request,
			IntrusivePtr_t<WriteResponse_t> &response) = 0;

		/**
		 Method Service Set
		 */
#if (UASDK_INCLUDE_METHOD_SERVICE_SET  > 0)
		 /*****************************************************************************/
		 /** \brief Begins async Call operation
		 *
		 * @param[in] requestId
		 * Async callback identifier
		 *
		 * @param[in] request
		 * Reference to Call request
		 *
		 * @param[in] onComplete
		 * Reference to Callback function when operation is complete
		 *
		 * @return
		 * Returns the status of the operation
		 */
		virtual Status_t BeginCall(uintptr_t requestId,
			IntrusivePtr_t<CallRequest_t> request,
			IntrusivePtr_t<ICallComplete_t> completeCallback) = 0;

		/*****************************************************************************/
		/** \brief Call operation
		*
		* @param[in] request
		* Reference to Call request
		*
		* @param[in] response
		* Result of Call response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Call(IntrusivePtr_t<CallRequest_t> request,
			IntrusivePtr_t<CallResponse_t> &response) = 0;
#endif
#if (UASDK_INCLUDE_SUBSCRIPTIONS > 0)
		/**
		 Subscriptions
		 */

		/*****************************************************************************/
		/** \brief Find subscription by subscription id
		*
		* @param[in] subscriptionId
		* Subscription id to be found
		*
		* @param[in] status
		* Result of the operation
		*
		* @return
		* Returns the Client subscription. An intrusive
		* reference counting Boost-style smart pointer to the IClientSubscription_t. The caller
		* must test the pointer before dereferencing it.
		*/
		virtual IntrusivePtr_t<IClientSubscription_t> FindSubscription(const IntegerId_t &subscriptionId,
			Status_t &status) = 0;

		/*****************************************************************************/
		/** \brief Get all the subscriptions
		*
		* @param[in] status
		* Result of the operation
		*
		* @return
		* Returns iterator list of subscription. An intrusive
		* reference counting Boost-style smart pointer to the IClientSubscription_t. The caller
		* must test the pointer before dereferencing it.
		*/
		virtual IntrusivePtr_t<const IIterator_t<IClientSubscription_t> > Subscriptions(Status_t &status) const = 0;

		/*****************************************************************************/
		/** \brief Get total number of subscriptions
		*
		* @return
		* Returns the total count of subscriptions found.
		*/
		virtual uint32_t SubscriptionCount() const = 0;

		/*****************************************************************************/
		/** \brief Begins async create subscription
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Create subscription request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginCreateSubscription(
			uintptr_t requestId,
			IntrusivePtr_t<CreateSubscriptionRequest_t> request,
			IntrusivePtr_t<IEstablishSubscriptionComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Create subscription
		*
		* @param[in] request
		* Reference to Create subscription request
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t CreateSubscription(
			IntrusivePtr_t<CreateSubscriptionRequest_t> request,
			IntrusivePtr_t<IClientSubscription_t> &subscription) = 0;

#if (UASDK_INCLUDE_TRANSFER_SUBSCRIPTIONS_SERVICE > 0)
		/*****************************************************************************/
		/** \brief Begins async transfer subscription
		*
		* @param[in] requestId
		* Async callback identifier
		*
    * @param[in] subscriptions
    * Reference to transfer subscriptions
		*
    * @param[in] sendInitialValues
    * The flag indicates if the first Publish response(s) after the TransferSubscriptions call
    * shall contain the current values of all Monitored Items in the Subscription where the
    * Monitoring Mode is set to Reporting
    *
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginTransferSubscriptions(
			uintptr_t requestId,
      IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<IClientSubscription_t> > > subscriptions,
      bool sendInitialValues,
      IntrusivePtr_t<ITransferSubscriptionsComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Transfer subscriptions
		*
    * @param[in] subscriptions
    * Reference to transfer subscriptions
    *
    * @param[in] sendInitialValues
    * The flag indicates if the first Publish response(s) after the TransferSubscriptions call
    * shall contain the current values of all Monitored Items in the Subscription where the
    * Monitoring Mode is set to Reporting
		*
		* @param[in] response
		* Result of Transfer response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t TransferSubscriptions(
      IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<IClientSubscription_t> > > subscriptions,
      bool sendInitialValues,
			IntrusivePtr_t<TransferSubscriptionsResponse_t> &response) = 0;
#endif //UASDK_INCLUDE_TRANSFER_SUBSCRIPTIONS_SERVICE

		/*****************************************************************************/
		/** \brief Begins async delete subscription
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Delete subscription request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginDeleteSubscriptions(
			uintptr_t requestId,
			IntrusivePtr_t<DeleteSubscriptionsRequest_t> request,
			IntrusivePtr_t<IDeleteSubscriptionsComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Delete subscriptions
		*
		* @param[in] request
		* Reference to Delete subscription request
		*
		* @param[in] response
		* Result of Delete response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t DeleteSubscriptions(
			IntrusivePtr_t<DeleteSubscriptionsRequest_t> request,
			IntrusivePtr_t<DeleteSubscriptionsResponse_t> &response) = 0;


		/*****************************************************************************/
		/** \brief Begins async setting publishing Mode
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Publishing mode request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginSetPublishingMode(uintptr_t requestId,
			IntrusivePtr_t<SetPublishingModeRequest_t> request,
			IntrusivePtr_t<ISetPublishingModeComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Sets publishing Mode
		*
		* @param[in] request
		* Reference to Publishing mode request
		*
		* @param[in] response
		* Result of Publishing mode response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t SetPublishingMode(IntrusivePtr_t<SetPublishingModeRequest_t> request,
			IntrusivePtr_t<SetPublishingModeResponse_t> &response) = 0;


		/*****************************************************************************/
		/** \brief Begins async publishing
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Publishing request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginPublish(uintptr_t requestId,
			IntrusivePtr_t<PublishRequest_t> request,
			IntrusivePtr_t<IPublishComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Publish operation
		*
		* @param[in] request
		* Reference to Publish request
		*
		* @param[in] response
		* Result of Publish response
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Publish(IntrusivePtr_t<PublishRequest_t> request,
			IntrusivePtr_t<PublishResponse_t> &response) = 0;

		/*****************************************************************************/
		/** \brief Begins async republishing
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Republishing request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t BeginRepublish(uintptr_t requestId,
			IntrusivePtr_t<RepublishRequest_t> request,
			IntrusivePtr_t<IRepublishComplete_t> onComplete) = 0;

		/*****************************************************************************/
		/** \brief Republish operation
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param[in] request
		* Reference to Republish request
		*
		* @param[in] onComplete
		* Reference to Callback function when operation is complete
		*
		* @return
		* Returns the status of the operation
		*/
		virtual Status_t Republish(
			IntrusivePtr_t<RepublishRequest_t> request,
			IntrusivePtr_t<RepublishResponse_t> &response) = 0;
#endif
	};
	/** @} */
}

#endif  //(UASDK_INCLUDE_CLIENT > 0)

#endif // _ICLIENT_SESSION_T_H_
