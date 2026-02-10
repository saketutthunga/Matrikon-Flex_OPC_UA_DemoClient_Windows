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
------------------------------------------------------------------------------- */

#include <iostream>
#include <vector>
#include <string.h>

//#include "uaclient_t.h"
#include "intrusive_ptr_t.h"
#include "safe_ref_count_t.h"
#include "opcua_endpoint_description_t.h"
#include "iclient_session_t.h"
#include "opcua_browse_request_t.h"
#include "opcua_browse_response_t.h"
#include "opcua_read_request_t.h"
#include "opcua_read_response_t.h"
#include "opcua_write_request_t.h"
#include "opcua_write_response_t.h"

#include "access_level_t.h"

#if (UASDK_INCLUDE_CLIENT < 1)
#error UASDK_INCLUDE_CLIENT must be set to 1
#endif

#include "opcua_identifiers.h"
#include "client_console_t.h"
#include "statuscodes_desc_t.h"
#include "helper_t.h"

using uasdk::String_t;
using uasdk::IntrusivePtr_t;
using uasdk::MakeIntrusive;
using uasdk::Status_t;
using uasdk::ScopedPtr_t;
using uasdk::Array_t;
using uasdk::UAClient_t;

void DisplayAttributes(ArrayUA_t<DataValue_t>& attributeResult, std::string title, bool& writeAccess);

int main(int argc, char *argv[])
{

	helper::PrintMenuTitle("Initializing...");
	IntrusivePtr_t<ClientConsole_t> clientproxy = MakeIntrusive<ClientConsole_t>();

	Status_t status = clientproxy->Initialise();

	if (status.IsBad())
	{
		StatusCodes::PrintStatusError("Initialization", status);
		return -1;
	}

	std::string input;
	std::string url;
	std::string selected_endpt_url = "";
	ArrayUA_t<EndpointDescription_t> endpt_desc_result;
	IntrusivePtr_t<EndpointDescription_t> selected_endpt_desc = MakeIntrusive<EndpointDescription_t>();


	if (argc == 1)
	{
		helper::PrintMenuTitle("Connection"); 

		printf("\n\t1. Discovery url\n");
		printf("\t2. Server Endpoint url\n");

		input = "@*0";
		while (input == "@*0")
		{
			std::cout << "\nEnter your selection>";
			std::cin >> input;
			std::cin.clear();
		}

		if (input == "2") {
			helper::PrintMenuTitle("Endpoint Url");

			std::cout << "Enter Server Endpoint Url>";
			std::cin >> input;

			selected_endpt_url = input;

			helper::PrintMenuTitle("Connecting...", selected_endpt_url);

			//if endpoint is input by argument then use none-anonymous for security
			//get policy from endpoint description

			status = clientproxy->GetEndpoints(selected_endpt_url.c_str(), endpt_desc_result);

			if (status.IsBad())
			{
				StatusCodes::PrintStatusError("GetEndpoints", status);
				return -1;
			}
		}
	}

    //process command arguments as endpoint if provided
    if (argc > 1)
    {
		selected_endpt_url = argv[1];
        helper::PrintMenuTitle("Connecting...", selected_endpt_url);

		//if endpoint is input by argument then use none-anonymous for security
		//get policy from endpoint description

		status = clientproxy->GetEndpoints(selected_endpt_url.c_str(), endpt_desc_result);

		if (status.IsBad())
		{
			StatusCodes::PrintStatusError("GetEndpoints", status);
			return -1;
		}
    }
	else if(input == "1")
	{
		//Discovery
		helper::PrintMenuTitle("Discovery");

        std::cout << "Enter Discovery Url> opc.tcp://";
		std::cin >> input;

		url = "opc.tcp://" + input; //opc.tcp://199.63.214.244:4840
		//url = "opc.tcp://199.63.214.244:53530";


		//Find Servers
		helper::PrintMenuTitle("Available Endpoints");

		ArrayUA_t<AppDescription_t> servers;
		status = clientproxy->FindServers(url.c_str(), servers);
		if (status.IsBad())
		{			
			StatusCodes::PrintStatusError("FindServers", status);			
			return -1;
		}

		uint32_t size = servers.Size();

		IntrusivePtr_t<AppDescription_t> appDescription;
		std::vector<std::string> endpt_urls;

		int discCount = 0;
		for (uint32_t index = 0; index < size; ++index)
		{
			appDescription = servers[index];

			//get app uri
			//ScopedPtr_t<Array_t<char> > serverAppUri;
			//appDescription->ApplicationUri().ToString(serverAppUri);

			std::string serverAppUri = helper::ToStdString(appDescription->ApplicationUri());
			//get app name
			//ScopedPtr_t<Array_t<char> > serverAppName;
			//appDescription->ApplicationName().Text().ToString(serverAppName);

			std::string serverAppName = helper::ToStdString(appDescription->ApplicationName().Text());

			//get app type in string
			std::string serverAppType = helper::GetApplicationType(appDescription->ApplicationType());

			//skip if its a discovery server
			if (serverAppType == "Discovery")
			{
				continue;
			}

			//print appname and endpoints
			//printf("\n\n[-]%s(%s)\n[%s]\n", serverAppName.c_str(), serverAppType.c_str(), serverAppUri.c_str());
			std::cout << std::endl;

			for (uint32_t idx = 0; idx < appDescription->DiscoveryUrls().Count(); ++idx)
			{
				discCount++;
				std::string serverUrl = helper::ToStdString(*appDescription->DiscoveryUrls()[idx]);
				endpt_urls.push_back(serverUrl.c_str());
				printf("\t%d. %s\n", discCount, serverUrl.c_str());
			}
		}


		uint32_t prompt_value = -2;

		if (selected_endpt_url.size() == 0)
		{
			while (prompt_value < 1 || prompt_value > endpt_urls.size())
			{

				printf("\nSelect an endpoint (1-%u) >", (uint32_t)endpt_urls.size());
				std::cin >> prompt_value;

				if (prompt_value >= 1 && prompt_value <= endpt_urls.size())
				{
					selected_endpt_url = endpt_urls.at(prompt_value - 1);

					//note: currently https not supported
					//check to see if its starts with opc.tcp
					std::size_t found_idx = selected_endpt_url.find_first_of("http", 0);

					//if not starts with opc.tcp reset the prompt
					if (found_idx == 0)
					{
						printf("\n%s", "Please note: Transport for http is NOT supported at this time.");
						prompt_value = -2;

						helper::PauseScreen();						
					}
				}
			}

			if (endpt_urls.size() > 0)
			{
				selected_endpt_url = endpt_urls.at(prompt_value - 1);
			}
			else
			{
				printf("\nNo endpoint selected.");

				helper::PauseScreen();
				return -1;
			}
		}


		//Get an Endpoint
		helper::PrintMenuTitle("Loading...", selected_endpt_url);

		status = clientproxy->GetEndpoints(selected_endpt_url.c_str(), endpt_desc_result);

		if (status.IsBad())
		{
			StatusCodes::PrintStatusError("GetEndpoints", status);
			return -1;
		}		
	}

	//print security modes
	helper::PrintMenuTitle("Channel - Security Policies", selected_endpt_url);
	printf("\n\n");

	for (uint32_t index = 0; index < endpt_desc_result.Count(); ++index)
	{

		//get security mode in string
		std::string security_mode = helper::GetSecurityMode(endpt_desc_result[index]->SecurityMode());

		//extract policy names from the uri for display			
		std::string policy = helper::ToStdString(endpt_desc_result[index]->SecurityPolicyUri());
		std::string str_policy = helper::GetPolicyNameFromUri(policy.c_str());

		//extract transport names from the uri for display
		std::string transport = helper::ToStdString(endpt_desc_result[index]->TransportProfileUri());
		std::string str_transport = helper::GetTransportNameFromUri(transport.c_str());

		printf("\t%u. %s - %s (%s)\n", index + 1, str_policy.c_str(), security_mode.c_str(), str_transport.c_str());

	}

	//get endpoint description for the selected security mode
	uint32_t prompt_value = -2;

	while (prompt_value < 1 || prompt_value > endpt_desc_result.Count())
	{
		printf("\n\nSelect Channel Encryption (1-%u) >", endpt_desc_result.Count());
		std::cin >> prompt_value;
	}

	selected_endpt_desc->CopyFrom(*endpt_desc_result[prompt_value - 1]);

	//print user identity tokens (message security) for the selected endpt desc
	//print message security modes

	helper::PrintMenuTitle("Message - User Tokens", selected_endpt_url);
	printf("\n\n");

	for (uint32_t index = 0; index < selected_endpt_desc->UserIdentityTokens().Count(); ++index)
	{

		std::string token_type = helper::GetUserTokenType(selected_endpt_desc->UserIdentityTokens()[index]->TokenType());

		//get the policy uri
		std::string policy = helper::ToStdString(selected_endpt_desc->UserIdentityTokens()[index]->SecurityPolicyUri());

		//extract policy names from the uri for display
		std::string str_policy = helper::GetPolicyNameFromUri(policy.c_str());

		printf("\t%u. %s (%s)\n", index + 1, token_type.c_str(), str_policy.c_str());
	}

	prompt_value = -2;
	while (prompt_value < 1 || prompt_value > selected_endpt_desc->UserIdentityTokens().Count())
	{
		printf("\n\nSelect Message Authentication (1-%u) >", (uint32_t)selected_endpt_desc->UserIdentityTokens().Count());
		std::cin >> prompt_value;
	}

	//check if the transport is supported
	std::string transport = helper::ToStdString(selected_endpt_desc->TransportProfileUri());
	std::string str_transport = helper::GetTransportNameFromUri(transport.c_str());
	
	std::size_t found_idx = str_transport.find_first_of("http", 0);

	if (found_idx == 0)
	{
		printf("\n%s", "Please note: Transport for http is NOT supported at this time.");

		helper::PauseScreen();
		return -1;
	}

	//Create a session
	IntrusivePtr_t<IClientSession_t> session;

	UserIdentityTokenType_t& selectedUserTokenPolicy = selected_endpt_desc->UserIdentityTokens()[prompt_value - 1]->TokenType();

  if (selectedUserTokenPolicy.Value() == UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_CERTIFICATE)
  {
#if (UASDK_INCLUDE_SECURITY > 0)
    IntrusivePtr_t<ClientUserCertificate_t> usercert = MakeIntrusive<ClientUserCertificate_t>();
    usercert->Initialise("./user.der", "./user_key.pem", "password");
    status = clientproxy->GetSession(*selected_endpt_desc, usercert, session);
#endif  //#if (UASDK_INCLUDE_SECURITY > 0)
	}
  else if (selectedUserTokenPolicy.Value() == UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_USERNAME) {

		std::string user, pwd;
		std::cout << std::endl;
		std::cout << "Enter Username:";
		std::cin >> user;
		std::cout << "Enter Password:";
		std::cin >> pwd;

		status = clientproxy->GetSession(*selected_endpt_desc, selectedUserTokenPolicy, user, pwd, session);
		if (status.IsBad() && status == OpcUa_BadUserAccessDenied)
		{
			printf("Access Denied: Invalid Username or Password.");

			helper::PauseScreen();
			return -1;
		}
	}	
	else {

		status = clientproxy->GetSession(*selected_endpt_desc, selectedUserTokenPolicy, session);
	}

	if (status.IsBad())
	{
		StatusCodes::PrintStatusError("GetSession", status);
		return -1;
	}


    //Browse Setup
	std::vector<BrowseItem_t> browseItems;
    IntrusivePtr_t<NodeIdNumeric_t> numeric_startnode = MakeIntrusive<NodeIdNumeric_t>();
    numeric_startnode->NamespaceIndex() = 0;
    numeric_startnode->Identifer() = OpcUaId_RootFolder; //85;
	
    IntrusivePtr_t<NodeId_t> startnode;
    startnode = numeric_startnode;

	BrowseItem_t browseItem;
	browseItem.nodeId = startnode;
	browseItem.displayName = "Root";
	browseItems.push_back(browseItem);

    IntrusivePtr_t<BrowseResult_t> browse_result;
    int refCount = -1;
	bool isVariableClass = false;
	std::string browsePath = "";
	
	IntrusivePtr_t<ReferenceDescription_t> reference = MakeIntrusive<ReferenceDescription_t>();
	
    while (input != "x" || refCount > 0)
    {		
		
      browse_result.reset();
      isVariableClass = false;

      status = clientproxy->Browse(session, startnode, browse_result);

      if (status.IsBad())
      {
        StatusCodes::PrintStatusError("Browse", status);
        return -1;
      }

      if (!browse_result.is_set())
      {
        StatusCodes::PrintStatusError("Browse Result", status);
        return -1;
      }


      browsePath = "";

      for (auto br = browseItems.begin(); br != browseItems.end(); ++br)
      {
        browsePath += br->displayName + "/";
      }

      helper::PrintMenuTitle("Browse", browsePath);



      refCount = browse_result->References().Size();
      if (refCount == 0)
      {
        printf("No results found.");
        startnode = browseItems.back().nodeId;
        browseItems.pop_back();
        helper::PauseScreen();
        continue;
      }
      else 
      {
        int idx = 0;
        IntrusivePtr_t<ReferenceDescription_t> reference;
        
        do
        {
          if (browse_result->References().Size() <= idx)
          {
            printf("\n\nInvalid Selection\n\n");
            helper::PauseScreen();

            std::cin.clear();
            helper::PrintMenuTitle("Browse", browsePath);
          }

          for (uint32_t index = 0; index < browse_result->References().Size(); index++)
          {
            reference = browse_result->References()[index];

            ScopedPtr_t<Array_t<char> > browseName;
            reference->BrowseName().Name().ToString(browseName);

            printf("\n\t%i. %s (%s)", index,
              browseName->Value(),
              helper::GetNodeClassName(reference->Nodeclass()).c_str());
          }

          printf("\n\n\t-----------------------------");
          printf("\n\t[-]back | [x]exit");

          //prompt for value selection
          printf("\n\nEnter selection >");
          std::cin >> input;

          if (input == "x")
            break;

          if (input == "-")
          {
            if (browseItems.empty())
            {
              break;
            }
            if (browseItems.size() > 1)
            {
              browseItems.pop_back();
              startnode = browseItems.back().nodeId;
            }

            continue;
          }


          idx = atoi(input.c_str());
        } while (browse_result->References().Size() <= idx);

        if (input == "x")
          break;

        if (input == "-")
        {
          if (browseItems.empty())
          {
            break;
          }

          continue;
        }

        reference = *browse_result->References()[idx];

        ExpandedNodeId_t &expandedNodeId = reference->NodeId();
        startnode = expandedNodeId.Nodeid();
						
        //prompt for operation 

        //check if the node is Variable class
        std::string nodeDisplayName = helper::ToStdString(reference->DisplayName().Text());
        isVariableClass = (reference->Nodeclass().Value() == NodeClass_t::OPCUA_NODECLASS_VARIABLE);
			
        //printf("\n(\033[1;32m%s\033[0m)ead?%s, (\033[1;32m%s\033[0m)rowse? %s","R",(isVariableClass ? ", (\033[1;32mW\033[0m)rite?" : ""),"B", (isVariableClass?"or (\033[1;32mM\033[0m)onitor?":""));
        printf("\n[%s]\n(%s)ead?%s, (%s)rowse? %s", nodeDisplayName.c_str(), "R", (isVariableClass ? ", (W)rite?" : ""), "B", (isVariableClass ? "or (M)onitor?" : ""));
        std::cin >> input;			

        if (input == "r" || input == "R")
        {
          //Read Attributes
          ArrayUA_t<DataValue_t> attributeResult;

          status = clientproxy->ReadAttributes(session, startnode, attributeResult);

          if (status.IsBad())
          {
            StatusCodes::PrintStatusError("AttributeRead", status);
            return -1;
          }				
				
          bool writeAccess;
          DisplayAttributes(attributeResult, nodeDisplayName, writeAccess);

          IntrusivePtr_t<DataValue_t> dataValue = attributeResult[AttributeId_t::ATTRIBUTE_ID_VALUE-1];
		
          startnode = browseItems.back().nodeId; //prevnode;

          if (!dataValue->Value().is_set())
          {
            continue;
          }				
												
          continue;
        }

        if (input == "w" || input == "W")
        {

          helper::PrintMenuTitle("Write Value");

          //get the datavalue to write to
          IntrusivePtr_t<DataValue_t> dataValueAccessLevel;
          status = clientproxy->ReadAttribute(session, startnode, dataValueAccessLevel, AttributeId_t::ATTRIBUTE_ID_USERACCESSLEVEL);

          if (status.IsBad())
          {
            StatusCodes::PrintStatusError("ReadValueAttribute", status);
            break;
          }

          bool writeAccess = helper::IsValueWritable(dataValueAccessLevel);
          if (!writeAccess)
          {
            printf("\nRead-Only - Value cannot be written.");
            helper::PauseScreen();
            startnode = browseItems.back().nodeId;
            continue;
          }

          //read Value attribute
          IntrusivePtr_t<DataValue_t> dataValue;
          status = clientproxy->ReadAttribute(session, startnode, dataValue, AttributeId_t::ATTRIBUTE_ID_VALUE);

          //from the Value, identify the type
          uint16_t namespcid = 0;
          uint32_t dataValueTypeId = dataValue->Value()->TypeId(namespcid);

          //display current value				
          printf("\n\nCurrent Value : %s", helper::GetValueForAttribute(dataValue, dataValueTypeId).c_str());

          //Write Op for String
          if (dataValueTypeId == OpcUaId_String)
          {
            printf("\n\nEnter string to write: ");
            std::cin >> input;

            status = clientproxy->WriteString(session, startnode, input.c_str());

            if (status.IsBad())
            {
            StatusCodes::PrintStatusError("Write Value", status);
            return -1;
            }
          }

          //Write Op for numbers OpcUaId_UInt16, OpcUaId_Int32, OpcUaId_UInt32, OpcUaId_Int64
          if (dataValueTypeId >= OpcUaId_Int16 && dataValueTypeId <= OpcUaId_Int64)
          {
            uint16_t promptvalue = 0;

            printf("\n\nEnter a number to write: ");
            std::cin >> promptvalue;

            status = clientproxy->WriteNumber(session, startnode, dataValueTypeId, promptvalue);

            if (status.IsBad())
            {
            StatusCodes::PrintStatusError("Write Value", status);
            return -1;
            }
          }
          else
          {
            printf("\nThis data type is not supported in this version.");
            helper::PauseScreen();
            startnode = browseItems.back().nodeId;
            continue;
          }

          //Read written value				
          status = clientproxy->ReadAttribute(session, startnode, dataValue, AttributeId_t::ATTRIBUTE_ID_VALUE);
          printf("\n\nValue written: %s", helper::GetValueForAttribute(dataValue, dataValueTypeId).c_str());

          helper::PauseScreen();
          startnode = browseItems.back().nodeId;
          continue;
        }

        if (input == "b" || input == "B")
        {				
          std::string browsename = helper::ToStdString(reference->BrowseName().Name());
				
          BrowseItem_t browseItem;
          browseItem.nodeId = startnode;
          browseItem.displayName = browsename;
          browseItems.push_back(browseItem);

          continue;
        }

        if (input == "m" || input == "M") 
        {
          if (!isVariableClass) break;
				
          //Monitor Item
          Status_t status = clientproxy->MonitorNode(session, startnode, nodeDisplayName);
          if (status.IsBad())
          {
          StatusCodes::PrintStatusError("Monitor", status);
          startnode = browseItems.back().nodeId;
          break;
          }

          startnode = browseItems.back().nodeId;
          continue;
        }
      }

      input = "x";
    }

    if (status.IsBad())
    {
        StatusCodes::PrintStatusError("Browse", status);
        return -1;
    }


	if (session.is_set())
	{
		session->Close(true);
	}

  std::cout << std::endl
            << std::endl;

	helper::PauseScreen();

  return 0;
}

void DisplayAttributes(ArrayUA_t<DataValue_t>& attributeResult, std::string title, bool& writeAccess) {
	
	helper::PrintMenuTitle("[Attributes - "+ title+"]");

	uint16_t namespcid = 0;
	uint32_t typeId = 0;
	uint32_t dataValueTypeId = 0; 	    

	for (uint32_t x = 1; x <= 21; x++)
	{

		IntrusivePtr_t<DataValue_t> dataValue = attributeResult[x - 1];

		if (!dataValue.is_set())
		{
			printf("\n**[%s] %s", "DataValue", "Not set...");
			break;
		}
		std::string attrib = helper::GetAttributeName(x);

		//move on if value is not set.
		if (!dataValue->Value().is_set())
		{
			printf("\n%02d.[%s]: N/A", x, attrib.c_str());
			continue;
		}

		namespcid = 0;
		typeId = dataValue->Value()->TypeId(namespcid);
		std::string datatype = helper::GetStdDataType(typeId);


		if (x == AttributeId_t::ATTRIBUTE_ID_NODECLASS)
		{

			NodeClass_t &node_class = static_cast<NodeClass_t &>(*dataValue->Value());

			printf("\n%02d.[%s]: DataType=%s, Value=%s", x, attrib.c_str(),
				datatype.c_str(), helper::GetNodeClassName(node_class).c_str());

			continue;
		}

		//for built-in AccessLevel
		if (x == AttributeId_t::ATTRIBUTE_ID_ACCESSLEVEL || x == AttributeId_t::ATTRIBUTE_ID_USERACCESSLEVEL)
		{
			AccessLevel_t &accessLevelByte = static_cast<AccessLevel_t &>(*dataValue->Value());

			printf("\n%02d.[%s]: DataType=%s, Value=%s", x, attrib.c_str(),
				datatype.c_str(), helper::GetAccessLevel(accessLevelByte.Value()).c_str());

			writeAccess = helper::IsValueWritable(dataValue);

			continue;
		}

		std::string value = helper::GetValueForAttribute(dataValue, dataValueTypeId);

		if (x == AttributeId_t::ATTRIBUTE_ID_VALUE)
		{
			//printf("\n%02d.[%s]:DataType=%s, \n\t\033[1;32mValue=%s\033[0m\n", x, attrib.c_str(), datatype.c_str(), value.c_str());

			printf("\n%02d.[%s]\n", x, attrib.c_str());
			printf("    ...... DataType: %s\n", datatype.c_str());
			printf("    ...... Value: %s\n", value.c_str());

			if (dataValue->SourceTimestamp().is_set()) {
				printf("    ...... SourceTimestamp: %s\n", helper::GetLocalTime(dataValue->SourceTimestamp()->Value()).c_str());				
			}
			
			printf("    ...... SourcePicoseconds: %i\n", dataValue->SourcePicoseconds().is_set()?dataValue->SourcePicoseconds()->Value():0);
			

			if (dataValue->ServerTimestamp().is_set()) {
				printf("    ...... ServerTimestamp: %s\n", helper::GetLocalTime(dataValue->ServerTimestamp()->Value()).c_str());
			}
			
			printf("    ...... ServerPicoseconds: %i\n", dataValue->ServerPicoseconds().is_set()?dataValue->ServerPicoseconds()->Value():0);
			
			//IntrusivePtr_t<StatusCode_t> status = dataValue->StatusCode();
			//if (status.is_set()) {
			//	
			//	printf("    ...... Status: %s (%x)\n", status->ValueAsStatus().IsGood() ? "Good" : "Bad", dataValue->StatusCode()->Value());
			//}
						
		}
		else
		{
			printf("\n%02d.[%s]:DataType=%s, Value=%s", x, attrib.c_str(),
				datatype.c_str(), value.c_str());
		}
	}

	helper::PauseScreen();
}
