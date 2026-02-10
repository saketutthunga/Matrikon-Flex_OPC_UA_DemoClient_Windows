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

#ifndef _BASIC_CLIENT_PUBLISH_MANAGER_T_H_
#define _BASIC_CLIENT_PUBLISH_MANAGER_T_H_

#include "uasdk_includes.h"

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#include "iclient_session_t.h"
#include "iref_count_t.h"
#include "allocatable_t.h"
#include "iclient_subscription_t.h"
#include "atomic_t.h"

namespace uasdk
{
	/** \addtogroup grpClient
	*@{*/

	/**
	 Callback interface implemented by objects wishing to receive notification
	 callbacks.
	 */
	class IClientPublishCallback_t : public IRefCount_t
	{
	public:

		/*****************************************************************************/
		/** \brief Sets the client notification callback
	  *
	  * @param [in] subscription
	  * The subscription associated with the response.
	  *
	  * @param[out] status
	  * Returns the status of the operation
	  *
	  * @param [in] response
	  * The publish response containing the notification message.
	  *
	  */
		virtual void OnNotification(
			IntrusivePtr_t<IClientSubscription_t> const &subscription,
			Status_t const &status,
			IntrusivePtr_t<PublishResponse_t> const &response) = 0;
	};


	/**
	 This implements the simplest possible client publishing management.
	 An instance of this class will issue one publish request per subscription
	 on the session it is initialized with, and will simply acknowledge Publish
	 responses with a corresponding requests forever.
	 NOTE: The implementation is currently extremely minimal.
	 */
	class BasicClientPublishManager_t : public IRefCount_t, public Allocatable_t
	{
		/**
		* \brief Internally used class for simple publish response handling.
		*/
		class PublishResponseHandler_t : public IPublishComplete_t
		{
			BasicClientPublishManager_t *parent;
		public:

			PublishResponseHandler_t();

			~PublishResponseHandler_t();

			/*****************************************************************************/
			/** \brief Initializes basic publish manager.
			*
			* @param[in] parent
			* Reference to basic client publish manager.
			*
			* @param [out] status
			* Returns the status of the operation.
			*
			*/
			Status_t Initialise(BasicClientPublishManager_t *a_parent);

			/*****************************************************************************/
			/** \brief Operation completed event
			*
			* @param[in] requestId
			* Async callback identifier
			*
			* @param [out] status
			* Returns the status of the operation.
			*
			* @param [out] response
			* The publish response from the server.
			*
			*/
			void OnCompleted(uintptr_t requestId,
				uasdk::Status_t result,
				IntrusivePtr_t<PublishResponse_t> response);

		private:
			PublishResponseHandler_t(PublishResponseHandler_t const &);
			PublishResponseHandler_t &operator=(PublishResponseHandler_t const &);
		};

		IntrusivePtr_t<IClientSession_t> session;
		IntrusivePtr_t<IClientPublishCallback_t> callback;
		IntrusivePtr_t<PublishResponseHandler_t> responseHandler;
    Atomic_t<uint32_t> pendingPublishResponses;
    Atomic_t<bool> stopSendingRequests;

		/*****************************************************************************/
		/** \brief Publish response call
		*
		* @param[in] requestId
		* Async callback identifier
		*
		* @param [out] result
		* Returns the status of the operation.
		*
		* @param [out] response
		* The publish response from the server.
		*
		*/
		void OnPublishResponse(uintptr_t requestId,
			uasdk::Status_t result,
			uasdk::IntrusivePtr_t<uasdk::PublishResponse_t> response);

	public:

		/**
		 Contructor. Initialise() must be called to make the object useable.
		 */
		BasicClientPublishManager_t();

		/** Destructor. */
		~BasicClientPublishManager_t();

		/*****************************************************************************/
		/** \brief Initialises the instance.
		*
		* @param[in] session
		* The session to manage publishing and callbacks for.
		*
		* @param [in] onComplete
		  * Reference to Callback function when operation is complete.
		*
		* @return
		* Returns the status of the operation.
		*
		*/
		Status_t Initialise(
			IntrusivePtr_t<IClientSession_t> const &session,
			IntrusivePtr_t<IClientPublishCallback_t> const &onComplete);

		/*****************************************************************************/
		/** \brief Gets the session
		*
		* @return
		* Session instance.
		*/
		IntrusivePtr_t<IClientSession_t> Session() const;

		/**
		 * \brief Stop sending requests and wait for pending requests to complete.
		 * NOTE: At present, this can wait forever is no responses arrive.
		 *
		 * @param [in] app
		 * Application instance for single thread case to drive the poll loop.
		 *
		 * @return
		 * Returns the status of the operation.
		 *
		 */
		Status_t Stop(IntrusivePtr_t<IApplication_t> const &app);

	private:

		// NO COPY
		BasicClientPublishManager_t(BasicClientPublishManager_t const &);
		BasicClientPublishManager_t &operator=(BasicClientPublishManager_t const &);
	};
	/** @} */
}

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#endif //_BASIC_CLIENT_PUBLISH_MANAGER_T_H_
