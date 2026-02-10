/* Copyright Notice
-------------------------------------------------------------------------------
                       COPYRIGHT (c) 2009 - 2017
                            HONEYWELL INC.,
                         ALL RIGHTS RESERVED.
-------------------------------------------------------------------------------
This software is a copyrighted work and/or information protected as a trade
secret. Legal rights of Honeywell Inc. in this software are distinct from
ownership of any medium in which the software is embodied. Copyright or trade
secret notices included must be reproduced in any copies authorized by
Honeywell Inc. The information in this software is subject to change without
notice and should not be considered as a commitment by Honeywell Inc.------------------------------------------------------------------------------- */

/**
    Console Client
    client_console.h
    Purpose: proxy class for UA SDK usage.

    @author Neil Nelson
    @version 2.4 17/11/16
*/

#ifndef CONSOLE_CLIENT_H
#define CONSOLE_CLIENT_H

#include <iostream>
#include <string.h>
#include <vector>

#include "uaclient_t.h"
#include "intrusive_ptr_t.h"
#include "allocatable_t.h"
#include "iref_count_t.h"
#include "opcua_node_class_t.h"
#include "opcua_browse_request_t.h"
#include "opcua_browse_response_t.h"
#include "opcua_data_change_notification_t.h"
#include "basic_client_publish_manager_t.h"
#include "client_publishcallback_t.h"
#include "statuscodes_desc_t.h"

#include "sys/stat.h"
#include "ua_security.h"
#include "iclient_user_certificate_t.h"


using namespace uasdk;

#if (UASDK_INCLUDE_SECURITY > 0)
class ClientUserCertificate_t : public Allocatable_t, public IClientUserCertificate_t
{
private:
  std::string publicKeyFilename;
  std::string privateKeyFilename;
  std::string privateKeyPassword;

  Status_t GetBytesFromFile(const char* filename, ByteString_t& bytes) const;

public:
  ClientUserCertificate_t();
  ~ClientUserCertificate_t();
  void Initialise(const char* filenameOfPublicKey, const char* filenameOfPrivateKey, const char* passwordOfPrivateKey);
  Status_t GetCertificateDER(ByteString_t& certificateDER) const;

  Status_t SignData(
    UA_Digest_t digestType,
    const ByteString_t& dataToSign,
    ByteString_t& signature) const;

};
#endif  //#if (UASDK_INCLUDE_SECURITY > 0)

class ClientConsole_t : public uasdk::Allocatable_t, public uasdk::IRefCount_t
{
  public:
    ClientConsole_t();
    ~ClientConsole_t();

    Status_t Initialise();

    Status_t FindServers(const char server_url[],
                         ArrayUA_t<AppDescription_t> &Servers);

    Status_t GetEndpoints(const char *server_url,
                          ArrayUA_t<uasdk::EndpointDescription_t> &endpointDescriptions);

    Status_t GetSession(uasdk::EndpointDescription_t &endpointDescription, 
						UserIdentityTokenType_t &selected_msg_token,
                        IntrusivePtr_t<IClientSession_t> &session);

	Status_t GetSession(uasdk::EndpointDescription_t &endpointDescription,
		UserIdentityTokenType_t &selected_msg_token,
		std::string user, 
		std::string password,
		IntrusivePtr_t<IClientSession_t> &session);

#if (UASDK_INCLUDE_SECURITY > 0)
  Status_t GetSession(const uasdk::EndpointDescription_t &endpointDescription,
    IntrusivePtr_t<const ClientUserCertificate_t> userCert,
    IntrusivePtr_t<IClientSession_t> &session);
#endif  //#if (UASDK_INCLUDE_SECURITY > 0)
    Status_t Browse(IntrusivePtr_t<IClientSession_t> &session,
                    const IntrusivePtr_t<NodeId_t> &start_node,
                    IntrusivePtr_t<BrowseResult_t> &browse_result);

    Status_t ReadAttributes(IntrusivePtr_t<IClientSession_t> &session,
                            const IntrusivePtr_t<NodeId_t> &read_node,
                            ArrayUA_t<DataValue_t> &attribute_result);

	Status_t ReadAttribute(IntrusivePtr_t<IClientSession_t> &session,
		const IntrusivePtr_t<NodeId_t> &read_node,
		IntrusivePtr_t<DataValue_t> &datavalue_result, uint16_t attribId);

    Status_t WriteNumber(IntrusivePtr_t<IClientSession_t> &session,
                        IntrusivePtr_t<NodeId_t> &write_node,
						uint32_t dataTypeId,
						uint16_t &value);

    Status_t WriteString(IntrusivePtr_t<IClientSession_t> &session,
                         IntrusivePtr_t<NodeId_t> &write_node,
                         const char* write_value);

	Status_t MonitorNode(IntrusivePtr_t<IClientSession_t> &session, IntrusivePtr_t<NodeId_t>& nodeToMonitor, std::string nodeDisplayName);

  private:
    IntrusivePtr_t<uasdk::UAClient_t> uaclient;

	IntrusivePtr_t<IClientSubscription_t> subscription;
	IntrusivePtr_t<BaseDataType_t> GetValueForTypeId(uint32_t& dataTypeId, uint16_t value);
	IntrusivePtr_t<BasicClientPublishManager_t> publisher;
	IntrusivePtr_t<ClientPublishCallback_t> publishCallback;
	uint32_t clientHandle = 1010;
	
	std::vector<IntrusivePtr_t<NodeId_t>> currentMonitoredItems;	

	// NO COPY!
    ClientConsole_t(ClientConsole_t const &);
    //ClientConsole_t &operator=(ClientConsole_t const &);
};

struct BrowseItem_t {
	 IntrusivePtr_t<NodeId_t> nodeId;
	 std::string displayName;
};

#endif
