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
notice and should not be considered as a commitment by Honeywell Inc.
-------------------------------------------------------------------------------
*/

/**
    Console Client
    client_console.cpp
    Purpose: proxy class for UA SDK usage.

    @author Neil Nelson
    @version 2.4 17/11/2017
*/

#include "client_console_t.h"

#include "certificate_generation_parameters_t.h"
#include "certificate_validation_options_t.h"
#include "opcua_find_servers_request_t.h"
#include "opcua_find_servers_response_t.h"
#include "opcua_get_endpoints_response_t.h"
#include "opcua_get_endpoints_request_t.h"
#include "iclient_session_t.h"
#include "client_session_parameters_t.h"
#include "icertificate_private_key_password_provider_t.h"

#include "attribute_id_mask_t.h"
#include "opcua_node_id_numeric_t.h"
#include "opcua_int16_t.h"
#include "opcua_uint64_t.h"
#include "opcua_node_id_string_t.h"
#include "opcua_browse_description_t.h"
#include "opcua_browse_request_t.h"
#include "opcua_browse_response_t.h"
#include "opcua_read_request_t.h"
#include "opcua_read_response_t.h"
#include "opcua_write_request_t.h"
#include "opcua_write_response_t.h"

#include "opcua_expanded_node_id_t.h"

#include "opcua_delete_subscriptions_request_t.h"
#include "opcua_delete_subscriptions_response_t.h"
#include "opcua_delete_monitored_items_request_t.h"
#include "opcua_delete_monitored_items_response_t.h"

#include <iostream>
#include <string.h>

using namespace uasdk;

class CertificatePrivateKeyPasswordProvider_t : public ICertificatePrivateKeyPasswordProvider_t, public Allocatable_t
{
public:
  virtual ~CertificatePrivateKeyPasswordProvider_t() {};

  virtual Status_t GetPassword(UA_CertificateType_t type, UA_CertificateGroup_t group, String_t& password) const
  {
    return password.CopyFrom("password");
  }
};



/**
 * @brief ClientConsole_t::Initialise
 * Bootstraps with default minimum connection info.
 * Note: For this Sample project always none/anonymous for security is assumed.
 * @return ua status code
 */
Status_t ClientConsole_t::Initialise()
{

  Status_t status;

  //create client instance.
  //use MakeIntrusive for allocating an object (Not abstract type) managed by IntrusivePtr_t.
  uaclient = MakeIntrusive<UAClient_t>();

  //check to see if the pointer is set to a valid object or not
  if (!uaclient.is_set())
  {
    return OpcUa_BadOutOfMemory;
  }

  IntrusivePtr_t<IClientConfiguration_t> configuration = UAClient_t::CreateConfiguration(status);
  if (!configuration.is_set())
  {
    return OpcUa_BadConfigurationError;
  }

  //setup certificate config

  //Following is _mandatory_ configuration - must provide client certificate location
  IntrusivePtr_t<String_t> securityCertificateDirectoryStoresPath = MakeIntrusive<String_t>();
  if (!securityCertificateDirectoryStoresPath.is_set())
  {
    return OpcUa_BadConfigurationError;
  }

  //sets directory path as project root path
  status = securityCertificateDirectoryStoresPath->CopyFrom(".");
  if (status.IsBad())
  {
    return OpcUa_BadConfigurationError;
  }

  
  //setup password provider
  IntrusivePtr_t<const ICertificatePrivateKeyPasswordProvider_t> passwordProvider = MakeIntrusive<CertificatePrivateKeyPasswordProvider_t>();
  if (!passwordProvider.is_set())
  {
    return status;
  }

  ClientCertificateValidationOptions_t validationOptions;

  //configure how certificates are validated
  validationOptions.suppressHostnameInvalid = true;
  validationOptions.suppressUriMismatch = true;

  configuration->DefaultCertificateValidationOptions(validationOptions);
  configuration->SecurityCertificateDirectoryStoresPath(securityCertificateDirectoryStoresPath);
  configuration->CertificatePrivateKeyPasswordProvider(passwordProvider);

  //sets no security policy
  //configuration->SendApplicationInstanceCertificateForSecurityPolicyNone(true);

  IntrusivePtr_t<AppDescription_t> applicationDescription = MakeIntrusive<AppDescription_t>();
  if (!applicationDescription.is_set())
  {
    return OpcUa_BadArgumentsMissing;
  }

  status = applicationDescription->ApplicationName().Text().CopyFrom("Matrikon OPC UA SDK Console Client");
  if (status.IsBad())
  {
    return status;
  }

  status = applicationDescription->ApplicationUri().CopyFrom("urn:App URI");
  if (status.IsBad())
  {
    return status;
  }

  status = applicationDescription->ApplicationType().Value() = ApplicationType_t::OPCUA_APPLICATION_TYPE_CLIENT;

  configuration->ApplicationDescription(applicationDescription);

  configuration->ClientCyclicRateInMs(100);

  //Initialize client with thread-pool size
#if (UASDK_INCLUDE_CLIENT_WINDOWS_LINUX_MT > 0)
  status = uaclient->Initialise(configuration, 5);
#else
  status = uaclient->Initialise(configuration);
#endif
  if (status.IsBad())
  {
    return status;
  }

#if (UASDK_INCLUDE_SECURITY > 0)
  //Security Cert setup

  status = uaclient->SecurityCreateCertificateDirectoryStores();
  if (status.IsBad())
  {
    return status;
  }

  status = uaclient->SecurityRefreshApplicationCertificateDirectoryStores();
  if (status.IsBad())
  {
    ;//Ignore initial error
  }

  //Try to validate certificates and create them if necessary
  status = uaclient->SecurityValidateApplicationInstanceCertificate(SECURITY_POLICY_BASIC128RSA15);
  if (status.IsBad())
  {
    //Create certificate
    IntrusivePtr_t<CertificateGenerationParameters_t> parameters = new RefCount_t<CertificateGenerationParameters_t>();
    if (!parameters.is_set())
    {
      return OpcUa_BadOutOfMemory;
    }

    parameters->type = UA_CERTIFICATE_TYPE_RSA_MIN_APPLICATION_TYPE;
    parameters->group = UA_CERTIFICATE_GROUP_DEFAULT_APPLICATION_GROUP;
    parameters->privateKeyBitLength = 1024;

    status = configuration->CertificatePrivateKeyPasswordProvider()->GetPassword(parameters->type, parameters->group, parameters->privateKeyPassword);
    if (status.IsBad())
    {
      return status;
    }

    parameters->start_date = UASDK_datetime();
    parameters->end_date = parameters->start_date.Value() + static_cast<int64_t>(315360e9);
    status = parameters->applicationUri.CopyFrom(applicationDescription->ApplicationUri());
    if (status.IsBad())
    {
      return status;
    }

    status = parameters->ipAddresses.Initialise(1);
    if (status.IsBad())
    {
      return status;
    }

    status = parameters->ipAddresses[0].CopyFrom("192.168.17.129");
    if (status.IsBad())
    {
      return status;
    }

    status = parameters->commonName.CopyFrom("MatrikonOPC Sample Client");
    if (status.IsBad())
    {
      return status;
    }

    status = uaclient->SecurityCreateSelfSignedApplicationInstanceCertificate(parameters);
    if (status.IsBad())
    {
      return status;
    }

    parameters->type = UA_CERTIFICATE_TYPE_RSA_SHA_256_APPLICATION_TYPE;
    parameters->privateKeyBitLength = 2048;

    status = uaclient->SecurityCreateSelfSignedApplicationInstanceCertificate(parameters);
    if (status.IsBad())
    {
      return status;
    }
  }

  status = uaclient->SecurityRefreshApplicationCertificateDirectoryStores();
  if (status.IsBad())
  {
    return status;
  }

  //End of Security Cert setup
#endif  //UASDK_INCLUDE_SECURITY

  //Initalize publisher subscriber
  publisher = MakeIntrusive<BasicClientPublishManager_t>();
  if (!publisher.is_set()) return status;

  publishCallback = MakeIntrusive<ClientPublishCallback_t>();
  if (!publishCallback.is_set()) return status;

  const String_t license;
  uaclient->Start(license);

  return OpcUa_Good;
}

/**
 * @brief ClientConsole_t::FindServers
 * Finds all the UA servers for a given server
 * @param server_url - server to lookup
 * @param servers - array of found UA servers.
 * @return ua status code
 */
Status_t ClientConsole_t::FindServers(const char server_url[],
                                      ArrayUA_t<AppDescription_t> &servers)
{

  Status_t status;

  IntrusivePtr_t<FindServersRequest_t> findServersRequest = MakeIntrusive<FindServersRequest_t>();

  findServersRequest->Header().RequestHandle() = 101;
  findServersRequest->Header().TimeoutHint() = 3000;
  findServersRequest->Header().Timestamp().Value(UASDK_datetime());
  findServersRequest->EndpointUrl().CopyFrom(server_url);

  IntrusivePtr_t<FindServersResponse_t> findServersResponse;

  status = uaclient->FindServers(findServersRequest, findServersResponse);
  if (status.IsBad())
  {
    return status;
  }

  status = findServersResponse->Header().ServiceResult().ValueAsStatus();
  if (status.IsBad())
  {
    return status;
  }

  status = servers.CopyFrom(findServersResponse->Servers());

  return status;
}
/**
 * @brief ClientConsole_t::GetEndpoints
 * Finds all the available endpoints for a given UA server.
 * Note: for this Sample project only opc.tcp is accepted.
 * @param server_url - UA server.
 * @param endpointDescriptions - array of endpoint descriptions.
 * @return ua status code
 */
Status_t ClientConsole_t::GetEndpoints(const char *server_url,
                                       ArrayUA_t<uasdk::EndpointDescription_t> &endpointDescriptions)
{
  Status_t status;

  //GetEndpoints
  IntrusivePtr_t<GetEndpointsRequest_t> getEndpointsRequest = MakeIntrusive<GetEndpointsRequest_t>();
  if (!getEndpointsRequest.is_set())
  {
    return status;
  }

  getEndpointsRequest->Header().RequestHandle() = 109;
  getEndpointsRequest->Header().TimeoutHint() = 3000;
  getEndpointsRequest->Header().Timestamp().Value(UASDK_datetime());

  //Some sample test servers.
  //server_url = "opc.tcp://10.0.2.15:48020";
  //server_url = "opc.tcp://10.0.2.15:51210/UA/SampleServer";

  getEndpointsRequest->EndpointUrl().CopyFrom(server_url);

  IntrusivePtr_t<GetEndpointsResponse_t> getEndpointsResponse;
  status = uaclient->GetEndpoints(getEndpointsRequest, getEndpointsResponse);

  if (status.IsBad() || !getEndpointsResponse.is_set())
  {
    return status;
  }

  status = getEndpointsResponse->Header().ServiceResult().ValueAsStatus();
  if (status.IsBad() || !getEndpointsResponse.is_set())
  {
    return status;
  }

  endpointDescriptions.CopyFrom(getEndpointsResponse->Endpoints());

  return status;
}

/**
 * @brief ClientConsole_t::GetSession
 *
 * @param endpointDescription - the endpoint to connect to.
 * @param session - returns established session.
 * @return ua status code
 */
Status_t ClientConsole_t::GetSession(uasdk::EndpointDescription_t &endpointDescription,
                                     UserIdentityTokenType_t &selected_msg_token,IntrusivePtr_t<IClientSession_t> &session)
{
  std::string dummy = "";

  return GetSession(endpointDescription, selected_msg_token, dummy, dummy, session);
}

Status_t ClientConsole_t::GetSession(uasdk::EndpointDescription_t &endpointDescription,
                                     UserIdentityTokenType_t &selected_msg_token,
                                     std::string user,
                                     std::string pwd,
                                     IntrusivePtr_t<IClientSession_t> &session)
{

  Status_t status;
  String_t sessionName;

  sessionName.CopyFrom("Session <Console Sample App>");

  //set session parameters
  IntrusivePtr_t<ClientSessionParameters_t> optionalParameters = MakeIntrusive<ClientSessionParameters_t>();
  optionalParameters->sessionName.CopyFrom(sessionName);
  optionalParameters->requestedSessionTimeoutInSecs = 6000;
  optionalParameters->channelParameters.trustServerTemporarily = true;
//  optionalParameters->channelParameters.validationOptions = MakeIntrusive<Ref_t<ClientCertificateValidationOptions_t> >();
//  if(!optionalParameters.is_set())
//  {
//    return OpcUa_BadOutOfMemory;
//  }
//  optionalParameters->channelParameters.validationOptions->suppressHostnameInvalid = true;
//  optionalParameters->channelParameters.validationOptions->suppressUriMismatch = true;

  status = optionalParameters->channelParameters.endpointUrl.CopyFrom(endpointDescription.EndpointUrl());


  if (status.IsBad())
  {
    return status;
  }

  //establish session based on provided User token
  std::string policy = helper::ToStdString(endpointDescription.SecurityPolicyUri());
  std::string str_policy = helper::GetPolicyNameFromUri(policy.c_str());

  //std::cout<< str_policy <<std::endl;
  //std::cout << helper::GetSecurityMode(endpointDescription.SecurityMode()) << std::endl;

  SecurityPolicy_t sec_pol = helper::GetSecurityPolicy(str_policy);
  if (sec_pol != SECURITY_POLICY_INVALID) {
    status = uaclient->SecurityValidateApplicationInstanceCertificate(sec_pol);
  }

  if (status.IsBad())
  {
    return status;
  }

#if (UASDK_INCLUDE_SECURITY > 0)
  status = uaclient->SecurityRefreshApplicationCertificateDirectoryStores();
  if (status.IsBad()) { return status; }
#endif  //#if (UASDK_INCLUDE_SECURITY > 0)

  if (selected_msg_token.Value() == UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_ANONYMOUS) {
    status = uaclient->EstablishAnonymousSession(endpointDescription, optionalParameters, session);
  }

  if (selected_msg_token.Value() == UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_USERNAME) {

    IntrusivePtr_t<String_t> username = MakeIntrusive<String_t>();
    IntrusivePtr_t<String_t> password = MakeIntrusive<String_t>();
    username->CopyFrom(user.c_str());
    password->CopyFrom(pwd.c_str());

    status = uaclient->EstablishUsernamePasswordSession(endpointDescription, optionalParameters, *username, *password, session);

  }

  return status;
}

#if (UASDK_INCLUDE_SECURITY > 0)
Status_t ClientConsole_t::GetSession(const EndpointDescription_t &endpointDescription, IntrusivePtr_t<const ClientUserCertificate_t> userCert, IntrusivePtr_t<IClientSession_t> &session)
{
  Status_t status;
  String_t sessionName;

  sessionName.CopyFrom("Session <Console Sample App>");

  //set session parameters
  IntrusivePtr_t<ClientSessionParameters_t> optionalParameters = MakeIntrusive<ClientSessionParameters_t>();
  optionalParameters->sessionName.CopyFrom(sessionName);
  //optionalParameters->requestedSessionTimeoutInSecs = 6000;
  optionalParameters->channelParameters.trustServerTemporarily = true;
  status = optionalParameters->channelParameters.endpointUrl.CopyFrom(endpointDescription.EndpointUrl());
  if (status.IsBad())
  {
    return status;
  }
//  optionalParameters->channelParameters.validationOptions = MakeIntrusive<Ref_t<ClientCertificateValidationOptions_t> >();
//  if(!optionalParameters.is_set())
//  {
//    return OpcUa_BadOutOfMemory;
//  }
//  optionalParameters->channelParameters.validationOptions->suppressHostnameInvalid = true;
//  optionalParameters->channelParameters.validationOptions->suppressUriMismatch = true;

  //establish session based on provided User token
  std::string policy = helper::ToStdString(endpointDescription.SecurityPolicyUri());
  std::string str_policy = helper::GetPolicyNameFromUri(policy.c_str());

  //std::cout<< str_policy <<std::endl;
  //std::cout << helper::GetSecurityMode(endpointDescription.SecurityMode()) << std::endl;

  SecurityPolicy_t sec_pol = helper::GetSecurityPolicy(str_policy);
  if (sec_pol != SECURITY_POLICY_INVALID)
  {
    status = uaclient->SecurityValidateApplicationInstanceCertificate(sec_pol);
  }

  if (status.IsBad())
  {
    return status;
  }

  status = uaclient->SecurityRefreshApplicationCertificateDirectoryStores();
  if (status.IsBad())
  {
    return status;
  }

  status = uaclient->EstablishUserCertificateSession(endpointDescription, optionalParameters, userCert, session);

  return status;
}
#endif  //#if (UASDK_INCLUDE_SECURITY > 0)

/**
 * @brief ClientConsole_t::Browse
 * Browse forward to a given node, and returns child nodes.
 * @param session - session to be browsed on.
 * @param startnode - node to start.
 * @param browse_result - child nodes.
 * @return ua status code
 */
Status_t ClientConsole_t::Browse(IntrusivePtr_t<IClientSession_t> &session,
                                 const IntrusivePtr_t<NodeId_t> &startnode,
                                 IntrusivePtr_t<BrowseResult_t> &browse_result)
{
  Status_t status;

  IntrusivePtr_t<BrowseRequest_t> browseRequest = MakeIntrusive<BrowseRequest_t>();
  IntrusivePtr_t<BrowseResponse_t> browseResponse;

  status = browseRequest->NodesToBrowse().Initialise(1);
  if (status.IsBad())
  {
    printf("Browse: Array init failed.");
    return -1;
  }

  ArrayUA_t<BrowseDescription_t> &browse_description = browseRequest->NodesToBrowse();
  browse_description[0] = MakeIntrusive<BrowseDescription_t>();

  //Set reference type
  IntrusivePtr_t<NodeIdNumeric_t> refTypeID(MakeIntrusive<NodeIdNumeric_t>());
  refTypeID->NamespaceIndex() = 0;
  refTypeID->Identifer() = OpcUaId_HierarchicalReferences; //33;

  //copy start node to browse description
  status = startnode->CopyToNodeId(browse_description[0]->NodeId());

  if (status.IsBad())
  {
    return status;
  }

  status = refTypeID->CopyToNodeId(browse_description[0]->RefTypeId());
  if (status.IsBad())
  {
    return status;
  }

  browse_description[0]->BrowseDirection().Value() = BrowseDirection_t::DIRECTION_FORWARD;
  browse_description[0]->IncludeSubtypes() = true;
  browse_description[0]->NodeclassMask() = 0;

  //specify all masks
  browse_description[0]->ResultMask().Value(0xff);

  //    //piped masks for all
  //    browse_description->ResultMask().Value(BrowseDescription_t::RESULT_MASK_NODE_CLASS |
  //                            BrowseDescription_t::RESULT_MASK_BROWSE_NAME |
  //                            BrowseDescription_t::RESULT_MASK_DISPLAY_NAME |
  //                            BrowseDescription_t::RESULT_MASK_REF_TYPE |
  //                            BrowseDescription_t::RESULT_MASK_TYPE_DEF |
  //                            BrowseDescription_t::RESULT_MASK_IS_FORWARD);

  if (status.IsBad())
  {
    return status;
  }

  //Construct browse response

  //Send request and wait for response
  status = session->Browse(browseRequest, browseResponse);
  if (status.IsBad())
  {
    return status;
  }

  if (browseResponse->Results().Size() == 0)
  {
    return status;
  }

  browse_result = browseResponse->Results()[0];

  status = browse_result->StatusCode().ValueAsStatus();

  return status;
}

/**
 * @brief ClientConsole_t::ReadAttributes
 * Read all 21 attribute values.
 * @param session - session to be read.
 * @param read_node - node to be read.
 * @param attribute_result - data value results.
 * @return ua status code
 */
Status_t ClientConsole_t::ReadAttributes(IntrusivePtr_t<IClientSession_t> &session,
                                         const IntrusivePtr_t<NodeId_t> &read_node,
                                         ArrayUA_t<DataValue_t> &attribute_result)
{
  Status_t status;

  IntrusivePtr_t<ReadRequest_t> readRequest = MakeIntrusive<ReadRequest_t>();
  readRequest->TimestampsToReturn().CopyFrom(TimestampsToReturn_t::RETURN_BOTH);

  IntrusivePtr_t<ReadResponse_t> readResponse;

  uint32_t totalAttribToRead = 21; //get all defined attributes
  status = readRequest->NodesToRead().Initialise(totalAttribToRead);

  if (status.IsBad())
  {
    printf("\nRead: Array init failed.");
    return -1;
  }

  ArrayUA_t<ReadValueId_t> &nodesToRead = readRequest->NodesToRead();

  //set all attributes for reading
  for (uint32_t i = 0; i < totalAttribToRead; i++)
  {

    nodesToRead[i] = MakeIntrusive<ReadValueId_t>();
    IntrusivePtr_t<ReadValueId_t> readvalue = nodesToRead[i];
    readvalue->AttributeId() = i + 1; //AttributeId_t::ATTRIBUTE_ID_DATATYPE;

    status = read_node->CopyToNodeId(readvalue->NodeId());
    if (status.IsBad())
    {
      StatusCodes::PrintStatusError("Read", status);
      break;
    }
  }

  if (status.IsBad())
  {
    return -1;
  }

  status = session->Read(readRequest, readResponse);

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  if (!readResponse.is_set())
  {
    return -1;
  }

  //check response
  status = readResponse->Header().ServiceResult().Value().Value();

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  status = attribute_result.CopyFrom(readResponse->Results());

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read Attributes Copy", status);
    return -1;
  }

  return status;
}


/**
* @brief ClientConsole_t::ReadValueAttribute
* Read only single Value attribute.
* @param session - session to be read.
* @param read_node - node to be read.
* @param datavalue_result - read result.
* @return ua status code
*/
Status_t ClientConsole_t::ReadAttribute(IntrusivePtr_t<IClientSession_t> &session,
                                        const IntrusivePtr_t<NodeId_t> &read_node,
                                        IntrusivePtr_t<DataValue_t> &datavalue_result, uint16_t attributeId)
{
  Status_t status;

  IntrusivePtr_t<ReadRequest_t> readRequest = MakeIntrusive<ReadRequest_t>();
  IntrusivePtr_t<ReadResponse_t> readResponse;

  status = readRequest->NodesToRead().Initialise(1);
  if (status.IsBad()) {printf("\nRead: Array init failed."); return -1;}

  ArrayUA_t<ReadValueId_t> &nodesToRead = readRequest->NodesToRead();

  nodesToRead[0] = MakeIntrusive<ReadValueId_t>();
  IntrusivePtr_t<ReadValueId_t> readvalue = nodesToRead[0];

  readvalue->AttributeId() = attributeId;
  read_node->CopyToNodeId(readvalue->NodeId());

  if (status.IsBad())
  { printf("\nRead: Array init failed."); return -1; }

  status = session->Read(readRequest, readResponse);

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  if (!readResponse.is_set())
  {
    return -1;
  }

  //check response
  status = readResponse->Header().ServiceResult().Value().Value();

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  datavalue_result = *readResponse->Results()[0];

  return status;
}



/**
 * @brief ClientConsole_t::WriteInt32
 * Shows how to write a single value of integer type.
 * @param session - session to be written on.
 * @param write_node - target node.
 * @param write_value - integer vaue to be written out.
 * @return ua status code
 */
Status_t ClientConsole_t::WriteNumber(IntrusivePtr_t<IClientSession_t> &session,
                                      IntrusivePtr_t<NodeId_t> &write_node,
                                      uint32_t dataTypeId,
                                      uint16_t &write_value)
{
  Status_t status;

  IntrusivePtr_t<WriteRequest_t> writeRequest = MakeIntrusive<WriteRequest_t>();
  IntrusivePtr_t<WriteResponse_t> writeResponse;

  status = writeRequest->NodesToWrite().Initialise(1);
  if (status.IsBad())
  {
    printf("Write: Array init failed.");
    return -1;
  }

  ArrayUA_t<WriteValue_t> &nodesToWrite = writeRequest->NodesToWrite();

  nodesToWrite[0] = MakeIntrusive<WriteValue_t>();
  nodesToWrite[0]->AttributeId() = AttributeId_t::ATTRIBUTE_ID_VALUE;
  nodesToWrite[0]->NodeId() = write_node;
  nodesToWrite[0]->DataValue() = MakeIntrusive<DataValue_t>();

  //based on the type create Write object with value

  IntrusivePtr_t<BaseDataType_t> value = GetValueForTypeId(dataTypeId, write_value);

  //*value = write_value;
  nodesToWrite[0]->DataValue()->Value() = value;

  status = session->Write(writeRequest, writeResponse);

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  if (!writeResponse.is_set())
  {
    return -1;
  }

  status = writeResponse->Header().ServiceResult().Value().Value();
  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  return status;
}


/**
 * @brief ClientConsole_t::WriteInt32
 * Shows how to write a single value of integer type.
 * @param session - session to be written on.
 * @param write_node - target node.
 * @param write_value - integer vaue to be written out.
 * @return ua status code
 */
Status_t ClientConsole_t::WriteString(IntrusivePtr_t<IClientSession_t> &session,
                                      IntrusivePtr_t<NodeId_t> &write_node,
                                      const char* write_value)
{
  Status_t status;

  IntrusivePtr_t<WriteRequest_t> writeRequest = MakeIntrusive<WriteRequest_t>();
  IntrusivePtr_t<WriteResponse_t> writeResponse;

  status = writeRequest->NodesToWrite().Initialise(1);
  if (status.IsBad())
  {
    printf("Write: Array init failed.");
    return -1;
  }

  ArrayUA_t<WriteValue_t> &nodesToWrite = writeRequest->NodesToWrite();

  nodesToWrite[0] = MakeIntrusive<WriteValue_t>();
  nodesToWrite[0]->AttributeId() = AttributeId_t::ATTRIBUTE_ID_VALUE;
  nodesToWrite[0]->NodeId() = write_node;
  nodesToWrite[0]->DataValue() = MakeIntrusive<DataValue_t>();

  //based on the type create Write object with value
  IntrusivePtr_t<String_t> value = MakeIntrusive<String_t>();
  value->CopyFrom(write_value);
  nodesToWrite[0]->DataValue()->Value() = *value;

  status = session->Write(writeRequest, writeResponse);

  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  if (!writeResponse.is_set())
  {
    return -1;
  }

  status = writeResponse->Header().ServiceResult().Value().Value();
  if (status.IsBad())
  {
    StatusCodes::PrintStatusError("Read", status);
    return -1;
  }

  return status;
}

/**
* @brief ClientConsole_t::GetValueForTypeId
* Helper function to get pointer for given datatype
* @param dataTypeId - ua data type id.
* @param value - number value to be written.
*/
IntrusivePtr_t<BaseDataType_t> ClientConsole_t::GetValueForTypeId(uint32_t& dataTypeId, uint16_t value)
{

  if (dataTypeId == OpcUaId_UInt16) {
    IntrusivePtr_t<UInt16_t> num = MakeIntrusive<UInt16_t>();
    *num = (uint16_t)value;

    return num;
  }

  if (dataTypeId == OpcUaId_UInt32) {
    IntrusivePtr_t<UInt32_t> num = MakeIntrusive<UInt32_t>();
    *num = (uint32_t)value;

    return num;
  }

  if (dataTypeId == OpcUaId_UInt64) {
    IntrusivePtr_t<UInt64_t> num = MakeIntrusive<UInt64_t>();
    *num = (uint64_t)value;

    return num;
  }

  if (dataTypeId == OpcUaId_Int16) {
    IntrusivePtr_t<Int16_t> num = MakeIntrusive<Int16_t>();
    *num = value;

    return num;
  }

  if (dataTypeId == OpcUaId_Int32) {
    IntrusivePtr_t<Int32_t> num = MakeIntrusive<Int32_t>();
    *num = (int32_t)value;

    return num;
  }

  if (dataTypeId == OpcUaId_Int64) {
    IntrusivePtr_t<Int64_t> num = MakeIntrusive<Int64_t>();
    *num = (int64_t)value;

    return num;
  }

  return NULL;
}

Status_t ClientConsole_t::MonitorNode(IntrusivePtr_t<IClientSession_t> &session, IntrusivePtr_t<NodeId_t>&nodeToMonitor, std::string nodeDisplayName)
{
  Status_t status;

  IntrusivePtr_t<CreateSubscriptionRequest_t> request = MakeIntrusive<CreateSubscriptionRequest_t>();
  request->Header().TimeoutHint() = 3000;
  request->RequestedPublishingInterval() = 1000.0;
  request->RequestedLifetimeCount() = 40u;
  request->RequestedMaxKeepAliveCount() = 10u;
  request->MaxNotificationsPerPublish() = 0u;
  request->PublishingEnabled() = true;
  request->Priority() = 0;


  if (!subscription.is_set()) {
    status = session->CreateSubscription(request, subscription);
    if (status.IsBad()) return status;
  }

  IntrusivePtr_t<CreateMonitoredItemsRequest_t> createMonitoredItemsRequest = MakeIntrusive<CreateMonitoredItemsRequest_t>();

  createMonitoredItemsRequest->SubscriptionId() = subscription->SubscriptionId();
  createMonitoredItemsRequest->TimestampsToReturn().Value() = TimestampsToReturn_t::RETURN_SERVER;
  if (status.IsBad()) return status;


  currentMonitoredItems.push_back(*nodeToMonitor);

  clientHandle++;

  std::vector<std::pair<std::string, std::string>>& monitoredItemNames = publishCallback->monitoredItemNames;
  std::string key = std::to_string(clientHandle) +":"+ nodeDisplayName;
  monitoredItemNames.push_back(std::make_pair(key, nodeDisplayName));

  uint32_t monItemSize = (uint32_t)currentMonitoredItems.size();
  status = createMonitoredItemsRequest->ItemsToCreate().Initialise(monItemSize);

  ArrayUA_t<MonItemCreateRequest_t> &items = createMonitoredItemsRequest->ItemsToCreate();

  for (uint32_t i = 0; i < currentMonitoredItems.size(); i++)
  {
    items[i] = MakeIntrusive<MonItemCreateRequest_t>();

    IntrusivePtr_t<NodeId_t> nodeId = currentMonitoredItems[i];
    items[i]->ItemToMonitor().NodeId() = nodeId;
    items[i]->ItemToMonitor().AttributeId() = AttributeId_t::ATTRIBUTE_ID_VALUE;
    items[i]->MonitoringMode().Value() = MonitoringMode_t::OPCUA_MONITORING_MODE_REPORTING;

    key = monitoredItemNames[i].first;

    int client_handle = std::stoi(helper::FetchUntilChar(key, ':'));
    items[i]->RequestedParameters().ClientHandle() = client_handle;//(clientHandle++);//1u;
    items[i]->RequestedParameters().SamplingInterval().Value(-1.0);
    items[i]->RequestedParameters().QueueSize() = 0;
    items[i]->RequestedParameters().DiscardOldest() = false;
  }

  IntrusivePtr_t<ArrayRef_t<IntrusivePtr_t<MonitoredItemOperationResult_t> > > monitoredItems;
  status = subscription->CreateMonitoredItems(createMonitoredItemsRequest, monitoredItems);
  if (status.IsBad()) return status;

  status = publisher->Initialise(session, publishCallback);
  if (status.IsBad()) return status;

  IntrusivePtr_t<AsyncOperation_t> asyncOp = new SafeRefCount_t<AsyncOperation_t>();
  asyncOp->Initialise(uaclient);
  publishCallback->Initialise(asyncOp);

  while (!helper::AnyKeyPressed())
  {
    uaclient->Poll();
  }

  publisher->Stop(uaclient);
  publishCallback->DeInitialise();

  //if (!asyncOp->WaitForResult().IsGood())
  //{
  //	printf("ERR WaitForResult() isBad()");
  //}

  //delete all monitored items
  //std::cout << "item count:"<<subscription->MonitoredItemCount() << std::endl;

  IntrusivePtr_t<DeleteMonitoredItemsRequest_t> deleteRequest = MakeIntrusive<DeleteMonitoredItemsRequest_t>();

  deleteRequest->Header().TimeoutHint() = 6000;
  deleteRequest->SubscriptionId() = subscription->SubscriptionId();
  status = deleteRequest->MonitoredItemIds().Initialise(subscription->MonitoredItemCount());

  IntrusivePtr_t<const uasdk::IIterator_t<IClientMonitoredItem_t> > itemIterator = subscription->MonitoredItems(status);
  itemIterator->ResetCurrent();

  for (uint32_t i = 0; i < subscription->MonitoredItemCount(); ++i)
  {
    IntrusivePtr_t<IClientMonitoredItem_t> item1 = itemIterator->First();
    IntegerId_t monitoredItemId1 = item1->MonitoredItemId();
    deleteRequest->MonitoredItemIds()[i].reset(new SafeRefCount_t<IntegerId_t>());
    *deleteRequest->MonitoredItemIds()[i] = monitoredItemId1;
  }

  IntrusivePtr_t<DeleteMonitoredItemsResponse_t> deleteResponse;
  status = subscription->DeleteMonitoredItems(deleteRequest, deleteResponse);
  if (status.IsBad()) return status;

  //Delete subscription
  IntrusivePtr_t<uasdk::DeleteSubscriptionsRequest_t> del_sub_request = uasdk::MakeIntrusive<uasdk::DeleteSubscriptionsRequest_t>();
  del_sub_request->Header().TimeoutHint() = 6000;

  IntrusivePtr_t<uasdk::DeleteSubscriptionsResponse_t> del_sub_response;
  status = session->DeleteSubscriptions(del_sub_request, del_sub_response);

  if (status.IsBad()) return status;

  return status;
}


/**
 * @brief ClientConsole_t::ClientConsole_t
 */
ClientConsole_t::ClientConsole_t()
{
}

/**
 * @brief ClientConsole_t::~ClientConsole_t
 */
ClientConsole_t::~ClientConsole_t()
{
}

#if (UASDK_INCLUDE_SECURITY > 0)

Status_t ClientUserCertificate_t::GetBytesFromFile(const char *filename, ByteString_t &bytes) const
{
  Status_t status = OpcUa_BadInvalidArgument;
  int fd = 0;
  struct stat buf;
#ifdef _MSC_VER
  FILE* fp = 0;
  errno_t err = fopen_s(&fp, filename, "rb");
  if (err != 0)
  {
    return OpcUa_BadInternalError;
  }
#else
  FILE* fp = fopen(filename, "r");
#endif
  if (fp)
  {
    fd = fileno(fp);
    fstat(fd, &buf);

    status = bytes.Initialise(buf.st_size);
    if (status.IsGood())
    {
      if ((int32_t)fread(bytes.Data(), sizeof(uint8_t), buf.st_size, fp) != buf.st_size)
      {
        status = OpcUa_BadInternalError;
      }
    }
  }
  else
  {
    status = OpcUa_BadInternalError;
  }

  if (fp)
  {
    fclose(fp);
  }

  return status;
}

ClientUserCertificate_t::ClientUserCertificate_t()
{

}

ClientUserCertificate_t::~ClientUserCertificate_t()
{

}

void ClientUserCertificate_t::Initialise(const char *filenameOfPublicKey, const char *filenameOfPrivateKey, const char *passwordOfPrivateKey)
{
  publicKeyFilename = filenameOfPublicKey;
  privateKeyFilename = filenameOfPrivateKey;
  privateKeyPassword = passwordOfPrivateKey;
}

Status_t ClientUserCertificate_t::GetCertificateDER(ByteString_t &certificateDER) const
{
  const char* filepath = publicKeyFilename.c_str();
  return GetBytesFromFile(filepath, certificateDER);
}

Status_t ClientUserCertificate_t::SignData(UA_Digest_t digestType, const ByteString_t &dataToSign, ByteString_t &signature) const
{
  const char* filepath = privateKeyFilename.c_str();
  ByteString_t keyPem;

  Status_t status = GetBytesFromFile(filepath, keyPem);
  if (status.IsBad())
  {
    return status;
  }

  //PEM data must be null terminated
  ByteString_t keyPemTerminated;
  status = keyPemTerminated.Initialise(keyPem.Length() + 1);
  if (status.IsBad())
  {
    return status;
  }

  UASDK_memcpy(keyPemTerminated.Data(), keyPem.Data(), keyPem.Length());
  keyPemTerminated.Data()[keyPemTerminated.Length() - 1] = '\0';

  const UA_Byte_string_t pkcs8_pem_private_key = keyPemTerminated.ToLegacy();

  String_t password;
  status = password.CopyFrom(privateKeyPassword.c_str());
  if (status.IsBad())
  {
    return status;
  }

  UA_UTF8_string_t private_key_password = password.ToLegacy();

  uintptr_t private_key_handle = 0;

  UA_Status_t status_ = UASecurity_get_private_key_handle(
        &pkcs8_pem_private_key,
        &private_key_password,
        &private_key_handle);
  if (status_ != OpcUa_Good)
  {
    return status_;
  }

  const UA_Byte_string_t data_to_sign = dataToSign.ToLegacy();

  UA_Byte_string_t signature_data = signature.ToLegacy();

  status_ = UASecurity_asymmetric_sign(digestType, private_key_handle, &data_to_sign, &signature_data);
  status = status_;

  if (private_key_handle > 0)
  {
    UASecurity_free_private_key_handle(private_key_handle);
  }

  return status;
}

#endif  //#if (UASDK_INCLUDE_SECURITY > 0)