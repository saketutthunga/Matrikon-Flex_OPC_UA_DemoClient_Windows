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

#ifndef _MONITORED_ITEM_OPERATION_RESULT_T_H_
#define _MONITORED_ITEM_OPERATION_RESULT_T_H_ 

#include "uasdk_includes.h" 

#if ((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#include "intrusive_ptr_t.h"
#include "iclient_monitored_item_t.h"

namespace uasdk
{

	class IClientMonitoredItem_t;
	/** \addtogroup grpClient
	*@{*/

  /*****************************************************************************/
  /** \brief Monotored Item Operation Result
  *
  * A class encapsulates the result from the oeprations of creating monitored items, monifying monitored items
  * and setting monitoring mode to monitored items.
  *
  */
	class MonitoredItemOperationResult_t : public IRefCount_t
	{
	public:
		MonitoredItemOperationResult_t();
		~MonitoredItemOperationResult_t();

		/*****************************************************************************/
		/** \brief Initializes a modifiable item.
		*
		* @param[out] status
    * Returns the status of the operation.
    *
    * @param[in] item to be modified.
		*
		*/
		void Initialise(Status_t const &status,
			IntrusivePtr_t<IClientMonitoredItem_t> const &item);

		/*****************************************************************************/
		/** \brief Gets the current status.
		*
		* @return
    * Returns the status of the operation.
		*
		*/
		Status_t Status() const;

		/*****************************************************************************/
		/** \brief Gets the monitored item.
		*
		* @return
    * Returns the monitored item.
		*
		*/
		IntrusivePtr_t<IClientMonitoredItem_t> Item() const;


	private:
		Status_t status_;
		IntrusivePtr_t<IClientMonitoredItem_t> item_;

		// NO COPY
		MonitoredItemOperationResult_t(MonitoredItemOperationResult_t const &);
		MonitoredItemOperationResult_t &operator=(MonitoredItemOperationResult_t const &);
	};
	/** @} */
}

#endif //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))

#endif  //_MONITORED_ITEM_OPERATION_RESULT_T_H_
