
#ifndef CONSOLE_CLIENTCALLBACK_H
#define CONSOLE_CLIENTCALLBACK_H

#include <iostream>
#include <string.h>
//#include <conio.h>

#include "uaclient_t.h"
#include "intrusive_ptr_t.h"
#include "opcua_data_change_notification_t.h"
#include "basic_client_publish_manager_t.h"

#include "helper_t.h"

using namespace uasdk;


class ClientPublishCallback_t : public IClientPublishCallback_t
{

private:
	IntrusivePtr_t<AsyncOperation_t> asyncOp;	
	bool update = false;

public:
	std::vector<std::pair<std::string, std::string>> monitoredItemNames;
	
	void Initialise(IntrusivePtr_t<AsyncOperation_t> notificationTriggeredOp)
	{						
		asyncOp = notificationTriggeredOp;			
		update = true;
	}

	void DeInitialise()
	{
		asyncOp->OnComplete(OpcUa_Good);
		update = false;
	}

	virtual void OnNotification(IntrusivePtr_t<IClientSubscription_t> const & subscription, Status_t const & status, IntrusivePtr_t<PublishResponse_t> const & response) override
	{
		if (!update) return;
		
        if (response.is_set() && subscription.is_set())
		{

			NotificationMessage_t &notificationMessage = response->NotificationMessage();			
			uint32_t size = notificationMessage.NotificationData().Size();
			
			//std::cout << size << std::endl;

            if (status.IsGood() && size > 0)
			{				
                helper::PrintMenuTitle("Monitor","Press any key for Menu...");
				
				//std::cout << "Got Notification:" << std::endl;
				//std::cout << "Status: " << status.Value() << std::endl;

				ArrayUA_t<ExtensibleParameter_t> &notificationData = notificationMessage.NotificationData();

				for (uint32_t i = 0; i < size; ++i)
				{
					if (notificationData[i].is_set())
					{						
						if (notificationData[i]->Payload().is_set())
						{
							uint16_t namespaceIndex = 0;
							uint32_t typeId = notificationData[i]->Payload()->TypeId(namespaceIndex);
							switch (typeId)
							{
								case OpcUaId_DataChangeNotification:
								{
									IntrusivePtr_t<DataChangeNotification_t>dataChange = uasdk::static_pointer_cast<DataChangeNotification_t>(notificationData[i]->Payload());
									//std::cout << "Number of items in data change notification: " << dataChange->MonitoredItems().Size()<< std::endl;

									std::string val = "";
									uint32_t clientHandle_received;
									IntrusivePtr_t<DataValue_t>dataValue;
									uint32_t dataValueTypeId;

									for (uint32_t i = 0; i < dataChange->MonitoredItems().Size(); i++)
									{
										 clientHandle_received = dataChange->MonitoredItems()[i]->ClientHandle().Value();
										 dataValue = dataChange->MonitoredItems()[i]->Value();
										 dataValueTypeId = dataValue->Value()->TypeId(namespaceIndex);										
										 val = helper::GetValueForAttribute(dataValue, dataValueTypeId).c_str();
										
										 //update the value for the item
										 for (size_t j = 0; j < monitoredItemNames.size(); j++)
										 {
											 //get the client handle
											 std::string key = monitoredItemNames[j].first;
                                             uint32_t client_handle = std::stoi(helper::FetchUntilChar(key, ':'));
											 							
											 //update the value for the item
											 if (client_handle == clientHandle_received) {
												 monitoredItemNames[j].second = val;
											 }
										 }

									}

									//print
									for (size_t j = 0; j < monitoredItemNames.size(); j++) {
										std::cout << monitoredItemNames[j].first << " = Value: " << monitoredItemNames[j].second << std::endl;
									}

									break;
								}

								default:
									break;
							}
						}
					}
				}
			}

		}

	}


};


#endif
