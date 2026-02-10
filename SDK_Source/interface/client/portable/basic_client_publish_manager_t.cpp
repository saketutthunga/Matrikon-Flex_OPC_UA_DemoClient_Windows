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

#include "basic_client_publish_manager_t.h"
#include "opcua_publish_request_t.h"
#include "opcua_publish_response_t.h"

namespace uasdk
{

BasicClientPublishManager_t::
PublishResponseHandler_t::PublishResponseHandler_t()
  : parent(NULL)
{}

BasicClientPublishManager_t::
PublishResponseHandler_t::~PublishResponseHandler_t()
{}

Status_t BasicClientPublishManager_t::
PublishResponseHandler_t::Initialise(BasicClientPublishManager_t *a_parent)
{
  // Weak pointer. Do not delete.
  this->parent = a_parent;
  return OpcUa_Good;
}

void BasicClientPublishManager_t::PublishResponseHandler_t::OnCompleted(
  uintptr_t requestId, 
  Status_t result, 
  IntrusivePtr_t<uasdk::PublishResponse_t> response)
{
  parent->OnPublishResponse(requestId, result, response);
}

BasicClientPublishManager_t::BasicClientPublishManager_t()
{
  pendingPublishResponses.Value(0);
  stopSendingRequests.Value(false);
}

BasicClientPublishManager_t::~BasicClientPublishManager_t()
{}

Status_t BasicClientPublishManager_t::Initialise(
  IntrusivePtr_t<IClientSession_t> const &a_session,
  IntrusivePtr_t<IClientPublishCallback_t> const &a_callback)
{
  Status_t status;

  pendingPublishResponses.Value(0);
  stopSendingRequests.Value(false);

  if (!a_session.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadInvalidArgument);
  }

  if (!a_callback.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadInvalidArgument);
  }

  session = a_session;
  
  callback = a_callback;
  
  responseHandler = MakeIntrusive<PublishResponseHandler_t>();
  if (!responseHandler.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
  }
  responseHandler->Initialise(this);

  uint32_t subscriptionCount = session->SubscriptionCount();
  for (uint32_t i = 0; i < subscriptionCount; ++i)
  {
    IntrusivePtr_t<PublishRequest_t> request = MakeIntrusive<PublishRequest_t>();
    if (!request.is_set())
    {
      UASDK_RETURN_BAD_STATUS(OpcUa_BadOutOfMemory);
    }

    status = session->BeginPublish(0, request, responseHandler);
    if (status.IsBad())
    {
      UASDK_RETURN_BAD_STATUS(status.Value());
    }

    pendingPublishResponses.Increment();
  }
  return OpcUa_Good;
}


void BasicClientPublishManager_t::OnPublishResponse(uintptr_t requestId,
  Status_t result,
  IntrusivePtr_t<PublishResponse_t> response)
{
//  if (!response.is_set())
//  {
//    return;
//  }
  
  if (pendingPublishResponses.Value() > 0)
  {
    pendingPublishResponses.Decrement();
  }
 
  IntrusivePtr_t<IClientSubscription_t> subscription;
  if (!stopSendingRequests.Value())
  {
    IntrusivePtr_t<PublishRequest_t> request = MakeIntrusive<PublishRequest_t>();
    if (!request.is_set())
    {
      return;
    }
    Status_t status;
    if(response.is_set() && response->Header().ServiceResult().ValueAsStatus().IsGood())
    {
      status = request->SubscriptionAcks().Initialise(1);
      if (status.IsBad())
      {
        return;
      }

      request->SubscriptionAcks()[0] = MakeIntrusive<SubscriptionAcknowledgment_t>();
      request->SubscriptionAcks()[0]->SequenceNumber() = response->NotificationMessage().SequenceNumber();
      request->SubscriptionAcks()[0]->SubscriptionId() = response->SubscriptionId();
    }

    status = session->BeginPublish(0, request, responseHandler);
    if (status.IsGood())
    {
      pendingPublishResponses.Increment();
    }

    if(response.is_set() && response->Header().ServiceResult().ValueAsStatus().IsGood())
    {
      subscription = session->FindSubscription(response->SubscriptionId(), status);
    }
//    if (!subscription.is_set() || status.IsBad())
//    {
//      return;
//    }

  }
  callback->OnNotification(subscription, result, response);

}

IntrusivePtr_t<IClientSession_t> BasicClientPublishManager_t::Session() const
{
  return session;
}

Status_t BasicClientPublishManager_t::Stop(IntrusivePtr_t<IApplication_t> const &app)
{
  if (!app.is_set())
  {
    UASDK_RETURN_BAD_STATUS(OpcUa_BadInvalidArgument);
  }
  stopSendingRequests.Value(true);
  Status_t status;
  do
  {
    status = app->Poll();
    if (status.IsBad())
    {
      return status;
    }
  } while (pendingPublishResponses.Value() > 0);
  return OpcUa_Good;
}

}

#endif  //((UASDK_INCLUDE_CLIENT > 0) && (UASDK_INCLUDE_SUBSCRIPTIONS > 0))
