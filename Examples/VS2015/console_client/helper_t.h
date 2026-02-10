/** Copyright Notice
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
	Helper
	helper.h
	Purpose: Provides helper utility functions

	@author Neil Nelson
	@version 1.1 21/11/16
*/

#ifndef CONSOLE_HELPER_H
#define CONSOLE_HELPER_H

#define EPOCH_DIFF 11644473600LL
#define SCALE_TO_S 10000000LL

#ifdef _WIN32
#include <conio.h>
//#include "stdafx.h"
#else
#include <sys/ioctl.h>
#include <sys/select.h>
#include <termios.h>
#include <stropts.h>
#endif

#include <sstream>
#include <algorithm>
#include <ctime>
#include <iostream>
#include <iomanip>

#include "attribute_id_mask_t.h"
#include "opcua_node_class_t.h"
#include "opcua_node_id_numeric_t.h"
#include "opcua_node_id_string_t.h"
#include "opcua_node_id_guid_t.h"
#include "opcua_node_id_opaque_t.h"
#include "access_level_t.h"

#include <string.h>

#include <stdio.h>
using namespace uasdk;

class helper {

public:
	/**
	 * @brief PauseScreen - pauses screen until any key is pressed.
	 */
	static void PauseScreen()
	{
		std::cout << std::endl
			<< std::endl;
		std::cout << "Press any key to continue...";

#ifdef _WIN32
		_getch();
#else
		std::cin.ignore().get();
#endif
	}

	/**
	 * @brief ClearScreen - clears standard output buffer.
	 */
	static void ClearScreen()
	{
#ifdef _WIN32
		std::system("cls");
#else
		// Assume POSIX
		std::system("clear");
#endif
	}

	static int AnyKeyPressed() {

#if _WIN32
		return _kbhit();
#else
		static const int STDIN = 0;
		static bool initialized = false;

		if (!initialized) {
			// Use termios to turn off line buffering
			termios term;
			tcgetattr(STDIN, &term);
			term.c_lflag &= ~ICANON;
			tcsetattr(STDIN, TCSANOW, &term);
			setbuf(stdin, NULL);
			initialized = true;
		}

		int bytesWaiting;
		ioctl(STDIN, FIONREAD, &bytesWaiting);
		return bytesWaiting;

#endif
	}


	/**
	 * @brief PrintMenuTitle -  clears the screen and prints the title.
	 * @param title to be printed.
	 */
	static void PrintMenuTitle(std::string title)
	{
		ClearScreen();
		std::cout << "---------------------------------" << std::endl;
		//std::cout << "\033[1;33m" << title << "\033[0m" << std::endl;
		std::cout << title << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}


	/**
	 * @brief PrintMenuTitle -  clears the screen and prints the title with subtitle.
	 * @param title to be printed.
	 */
	static void PrintMenuTitle(std::string title, std::string subtitle)
	{
		ClearScreen();
		std::cout << "---------------------------------" << std::endl;
		//std::cout << "\033[1;33m" << title << "\033[0m" << std::endl;
		std::cout << title << std::endl;
		std::cout << subtitle << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}

	/**
	 * @brief converts UASDK string to standard string.
	 * @param[in] reference to String to be converted.
	 * @return converted standard string value.
	 */
  static std::string ToStdString(const String_t &t_string)
	{
		if (t_string.IsNull()) return "";

		ScopedPtr_t<Array_t<char> > result;
		t_string.ToString(result);

		if (result->Count() == 0)
			return "";

		return result->Value();
	}

	/** get application type as string value
	 *
	 * @param[in] reference to application type (enum value)
	 * @return string representation of enum value.
	 */
	static std::string GetApplicationType(ApplicationType_t &application_type)
	{
		switch (application_type.Value())
		{
		case ApplicationType_t::OPCUA_APPLICATION_TYPE_DISCOVERY_SERVER:
			return "Discovery";
		case ApplicationType_t::OPCUA_APPLICATION_TYPE_CLIENT:
			return "Client";
		case ApplicationType_t::OPCUA_APPLICATION_TYPE_SERVER:
			return "Server";
		case ApplicationType_t::OPCUA_APPLICATION_TYPE_CLIENT_AND_SERVER:
			return "Client & Server";
		case ApplicationType_t::OPCUA_APPLICATION_TYPE_END:
			return "End";
		}

		return "Unknown";
	}

	/** get security mode as string value
	 *
	 * @param[in] reference to security mode (enum value)
	 * @return string representation of enum value.
	 */
	static std::string GetSecurityMode(const MessageSecurityMode_t &security_mode)
	{
		switch (security_mode.Value())
		{
		case MessageSecurityMode_t::OPCUA_MESSAGE_SECURITY_MODE_INVALID:
			return "Invalid";
		case MessageSecurityMode_t::OPCUA_MESSAGE_SECURITY_MODE_NONE:
			return "None";
		case MessageSecurityMode_t::OPCUA_MESSAGE_SECURITY_MODE_SIGN:
			return "Sign";
		case MessageSecurityMode_t::OPCUA_MESSAGE_SECURITY_MODE_SIGNANDENCRYPT:
			return "Sign & Encrypt";
		case MessageSecurityMode_t::OPCUA_MESSAGE_SECURITY_MODE_END:
			return "End";
		}

		return "Unknown";
	}

	/** get security policy as enum value (SecurityPolicy_t)
	*
	* @param[in] reference to security text (string)
	* @return enum representation of string.
	*/
	static SecurityPolicy_t GetSecurityPolicy(std::string security_mode)
	{
		std::transform(security_mode.begin(), security_mode.end(), security_mode.begin(), ::tolower);

		if (security_mode=="basic128rsa15") {
			return SecurityPolicy_t::SECURITY_POLICY_BASIC128RSA15;
		}

		if (security_mode == "basic256") {
			return SecurityPolicy_t::SECURITY_POLICY_BASIC256;
		}

		if (security_mode == "basic256sha256") {
			return SecurityPolicy_t::SECURITY_POLICY_BASIC256SHA256;
		}

		return SecurityPolicy_t::SECURITY_POLICY_INVALID;
	}

	/** get user token type as string value
	 *
	 * @param[in] reference to token type (enum value)
	 * @return string representation of enum value.
	 */
	static std::string GetUserTokenType(const UserIdentityTokenType_t &token)
	{

		switch (token.Value())
		{
		case UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_ANONYMOUS:
			return "Anonymous";
		case UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_USERNAME:
			return "Username";
		case UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_CERTIFICATE:
			return "Certificate";
		case UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_ISSUEDTOKEN:
			return "Issued Token";
		case UserIdentityTokenType_t::OPCUA_USER_IDENTITY_TOKEN_TYPE_END:
			return "End";
		}

		return "Unknown";
	}

	/** extracts policy names from given uri
	 *
	 * @param[in] pointer to uri
	 * @return policy name
	 */
	static std::string GetPolicyNameFromUri(const char *uri)
	{
		std::string result = (uri == NULL) ? "None" : uri;
		std::size_t found_idx = result.find_last_of("#"); //delimeter(#) as in UA spec
		result = result.substr(found_idx + 1);

		return result;
	}

	/** extracts trasport uri name from given uri
	*
	* @param[in] pointer to uri
	* @return transport name
	*/
	static std::string GetTransportNameFromUri(const char *uri)
	{
		std::string result = (uri == NULL) ? "None" : uri;
		std::size_t found_idx = result.find_last_of("//"); //delimeter(#) as in UA spec
		result = result.substr(found_idx + 1);

		return result;
	}

	/** get node class as string value
	 *
	 * @param[in] reference to node class
	 * @return string representation of the node class name.
	 */
	static std::string GetNodeClassName(NodeClass_t &node_class)
	{
		switch (node_class.Value())
		{
		case NodeClass_t::OPCUA_NODECLASS_OBJECT:
			return "Objects";
		case NodeClass_t::OPCUA_NODECLASS_VARIABLE:
			return "Variable";
		case NodeClass_t::OPCUA_NODECLASS_METHOD:
			return "Method";
		case NodeClass_t::OPCUA_NODECLASS_OBJECT_TYPE:
			return "Object Type";
		case NodeClass_t::OPCUA_NODECLASS_VARIABLE_TYPE:
			return "Variable Type";
		case NodeClass_t::OPCUA_NODECLASS_REFERENCE_TYPE:
			return "Reference Type";
		case NodeClass_t::OPCUA_NODECLASS_DATA_TYPE:
			return "Data Type";
		case NodeClass_t::OPCUA_NODECLASS_VIEW:
			return "Views";
		default:
			return "Unknown";
		}

		return "Unknown";
	}

	/** get access level as string value
	 *
	 * @param[in] access level
	 * @return string representation of the value.
	 */
	static std::string GetAccessLevel(uint8_t access_level)
	{

		switch (access_level >> 1)
		{
		case AccessLevel_t::BIT_CURRENT_READ:
			return "Read";

		case AccessLevel_t::BIT_CURRENT_WRITE:
			return "Read & Write";

		case AccessLevel_t::BIT_HISTORY_READ:
			return "History Read";

		case AccessLevel_t::BIT_HISTORY_WRITE:
			return "History Read & Write";

		case AccessLevel_t::BIT_RESERVED_4:
			return "Reserved 4";
		case AccessLevel_t::BIT_STATUS_WRITE:
			return "Status Write";
		case AccessLevel_t::BIT_TIMESTAMP_WRITE:
			return "Timestamp Write";
		case AccessLevel_t::BIT_RESERVED:
			return "Reserved";

		default:
			break;
		}
		return "unknown";
	}

	/** get standard data type as string value
	 *
	 * @param[in] identifier
	 * @return string representation of the value.
	 */
	static std::string GetStdDataType(uint32_t identifier)
	{
		switch (identifier)
		{
		case OpcUaId_BaseDataType:
			return "Base Data Type";
		case OpcUaId_Number:
			return "Number";
		case OpcUaId_Integer:
			return "Integer";
		case OpcUaId_UInteger:
			return "UInteger";
		case OpcUaId_Enumeration:
			return "Enumeration";
		case OpcUaId_Boolean:
			return "Boolean";
		case OpcUaId_SByte:
			return "SByte";
		case OpcUaId_Byte:
			return "Byte";
		case OpcUaId_Int16:
			return "Int16";
		case OpcUaId_UInt16:
			return "UInt16";
		case OpcUaId_Int32:
			return "Int32";
		case OpcUaId_UInt32:
			return "UInt32";
		case OpcUaId_Int64:
			return "Int64";
		case OpcUaId_UInt64:
			return "UInt64";
		case OpcUaId_Float:
			return "Float";
		case OpcUaId_Double:
			return "Double";
		case OpcUaId_String:
			return "String";
		case OpcUaId_DateTime:
			return "DateTime";
		case OpcUaId_Guid:
			return "Guid";
		case OpcUaId_ByteString:
			return "ByteString";
		case OpcUaId_XmlElement:
			return "XmlElement";
		case OpcUaId_NodeId:
			return "NodeId";
		case OpcUaId_ExpandedNodeId:
			return "ExpandedNodeId";
		case OpcUaId_StatusCode:
			return "StatusCode";
		case OpcUaId_QualifiedName:
			return "QualifiedName";
		case OpcUaId_LocalizedText:
			return "LocalizedText";
		case OpcUaId_Structure:
			return "Structure";
		case OpcUaId_DataValue:
			return "DataValue";
		case OpcUaId_DiagnosticInfo:
			return "DiagnosticInfo";
		case OpcUaId_Image:
			return "Image";
		default:
			break;
		}

		std::string result;
		std::stringstream out;
		out << identifier;
		result = out.str();

		return result;
	}

	/** get attribute id as string value
	 *
	 * @param[in] attribute identifier
	 * @return string representation of the value.
	 */
	static std::string GetAttributeName(uint32_t attrib_id)
	{
		switch (attrib_id)
		{

		case AttributeId_t::ATTRIBUTE_ID_INVALID:
			return "Invalid";
		case AttributeId_t::ATTRIBUTE_ID_NODEID:
			return "NodeId";
		case AttributeId_t::ATTRIBUTE_ID_NODECLASS:
			return "NodeClass";
		case AttributeId_t::ATTRIBUTE_ID_BROWSENAME:
			return "BrowseName";
		case AttributeId_t::ATTRIBUTE_ID_DISPLAYNAME:
			return "DisplayName";
		case AttributeId_t::ATTRIBUTE_ID_DESCRIPTION:
			return "Description";
		case AttributeId_t::ATTRIBUTE_ID_WRITEMASK:
			return "WriteMask";
		case AttributeId_t::ATTRIBUTE_ID_USERWRITEMASK:
			return "UserWriteMask";
		case AttributeId_t::ATTRIBUTE_ID_ISABSTRACT:
			return "IsAbstract";
		case AttributeId_t::ATTRIBUTE_ID_SYMMETRIC:
			return "Symmetric";
		case AttributeId_t::ATTRIBUTE_ID_INVERSENAME:
			return "InverseName";
		case AttributeId_t::ATTRIBUTE_ID_CONTAINSNOLOOPS:
			return "ContainsNoLoops";
		case AttributeId_t::ATTRIBUTE_ID_EVENTNOTIFIER:
			return "EventNotifier";
		case AttributeId_t::ATTRIBUTE_ID_VALUE:
			return "Value";
		case AttributeId_t::ATTRIBUTE_ID_DATATYPE:
			return "DataType";
		case AttributeId_t::ATTRIBUTE_ID_VALUERANK:
			return "ValueRank";
		case AttributeId_t::ATTRIBUTE_ID_ARRAYDIMENSIONS:
			return "ArrayDimensions";
		case AttributeId_t::ATTRIBUTE_ID_ACCESSLEVEL:
			return "AccessLevel";
		case AttributeId_t::ATTRIBUTE_ID_USERACCESSLEVEL:
			return "UserAccessLevel";
		case AttributeId_t::ATTRIBUTE_ID_MINIMUMSAMPLINGINTERVAL:
			return "SamplingInterval";
		case AttributeId_t::ATTRIBUTE_ID_HISTORIZING:
			return "Historizing";
		case AttributeId_t::ATTRIBUTE_ID_EXECUTABLE:
			return "Executable";
		case AttributeId_t::ATTRIBUTE_ID_USEREXECUTABLE:
			return "UserExecutable";

		default:
			break;
		}

		std::string result;
		std::stringstream out;
		out << attrib_id;
		result = out.str();

		return result;
	}

	/** verifies whether given data value can be written to.
	 *
	 * @param[in] data value
	 * @return true if the data value can be written to, otherwise false.
	 */
	static bool IsValueWritable(IntrusivePtr_t<DataValue_t> dataValue)
	{
		AccessLevel_t &accessLevelByte = static_cast<AccessLevel_t &>(*dataValue->Value());

		bool result = ((accessLevelByte.Value() >> 1) == AccessLevel_t::BIT_CURRENT_WRITE ||
			(accessLevelByte.Value() >> 1) == AccessLevel_t::BIT_HISTORY_WRITE);

		return result;
	}

	/** provides runtime cast conversion
	 *
	 * @param[in] expanded node id
	 * @return converted value.
	 */
	template <class T>
	static IntrusivePtr_t<T> CastNodeId(ExpandedNodeId_t &expandedNodeId)
	{
		IntrusivePtr_t<T> converted_node;
		converted_node = RuntimeCast<T *>(*expandedNodeId.Nodeid());

		return converted_node;
	}

	/** extracts until given delimeter
	*
	* @param[in] pointer to delimter char
	* @return extracted value
	*/
	static std::string FetchUntilChar(std::string str, const char delimeter)
	{

		std::size_t found_idx = str.find_first_of(delimeter);
		std::string result = str.substr(0, found_idx);

		return result;
	}

	/** get attribute value as string
	 *
	 * @param[in] data value and identifier
	 * @return string representation of the readable value.
	 */
	static std::string GetValueForAttribute(IntrusivePtr_t<DataValue_t> dataValue, uint32_t &dataValueTypeId)
	{
		std::string result = "";
		std::stringstream int_result;

		uint16_t namespcid = 0;
		dataValueTypeId = dataValue->Value()->TypeId(namespcid);

		switch (dataValueTypeId)
		{

		case OpcUaId_NodeId:
		{
			const NodeId_t &node = static_cast<const NodeId_t &>(*dataValue->Value());

			if (node.NodeIdIdentiferType() == NodeId_t::NODEID_IDENTIFIER_NUMERIC)
			{
				IntrusivePtr_t<NodeIdNumeric_t> numNode = MakeIntrusive<NodeIdNumeric_t>();
				numNode->CopyFrom(node);

				//discover typeid for nodeid

				result = "Numeric";

				int_result << numNode->NamespaceIndex().Value();
				result += " Namespace=" + int_result.str();

				dataValueTypeId = numNode->Identifer().Value();
				std::stringstream type_result;
				type_result << dataValueTypeId;
				result += " Identifier=" + type_result.str();
			}

			if (node.NodeIdIdentiferType() == NodeId_t::NODEID_IDENTIFIER_STRING)
			{
				IntrusivePtr_t<NodeIdString_t> strNode = MakeIntrusive<NodeIdString_t>();
				strNode->CopyFrom(node);

				//discover typeid for nodeid
				std::string identifier = ToStdString(strNode->Identifer());
				printf("IdType=String Namespace=%u Identifier=%s ", strNode->NamespaceIndex().Value(), identifier.c_str());
			}

			break;
		}

		case OpcUaId_NodeClass:
		{
			NodeClass_t &node_class = static_cast<NodeClass_t &>(*dataValue->Value());

			result = GetNodeClassName(node_class);
			break;
		}

		case OpcUaId_Boolean:
		{
			const Boolean_t &bVal = static_cast<const Boolean_t &>(*dataValue->Value());
			result = (bVal.Value() ? "true" : "false");
			break;
		}

		case OpcUaId_Int32:
		{
			const Int32_t &iVal = static_cast<const Int32_t &>(*dataValue->Value());
			//printf("value=%i",iVal.Value());

			int_result << iVal.Value();
			result = int_result.str();

			break;
		}

		case OpcUaId_Int64:
		{
			const Int64_t &iVal = static_cast<const Int64_t &>(*dataValue->Value());
			//printf("value=%lu",iVal.Value());
			int_result << iVal.Value();
			result = int_result.str();
			break;
		}

		case OpcUaId_UInt32:
		{
			const UInt32_t &iVal = static_cast<const UInt32_t &>(*dataValue->Value());
			//printf("value=%u",iVal.Value());
			int_result << iVal.Value();
			result = int_result.str();
			break;
		}

		case OpcUaId_UInt64:
		{
			const Int64_t &iVal = static_cast<const Int64_t &>(*dataValue->Value());
			//printf("value=%lu",iVal.Value());
			int_result << iVal.Value();
			result = int_result.str();
			break;
		}

		case OpcUaId_String:
		{
			String_t &sVal = static_cast<String_t &>(*dataValue->Value());

			//printf("value=%s",ToStdString(sVal).c_str());
			result = ToStdString((sVal));
			break;
		}

		case OpcUaId_Double:
		{
			const Double_t &iVal = static_cast<const Double_t &>(*dataValue->Value());
			//printf("value=%f",iVal.Value());
			std::stringstream dbl_result;
			dbl_result << iVal.Value();
			result = dbl_result.str();

			break;
		}

		case OpcUaId_QualifiedName:
		{
			QualifiedName_t &sVal = static_cast<QualifiedName_t &>(*dataValue->Value());
			result = ToStdString(sVal.Name());

			break;
		}

		case OpcUaId_LocalizedText:
		{
			LocalizedText_t &sVal = static_cast<LocalizedText_t &>(*dataValue->Value());
			result = ToStdString(sVal.Text());

			break;
		}

		case OpcUaId_DateTime:
		{
			DateTime_t &date = static_cast<DateTime_t &>(*dataValue->Value());
			result = GetLocalTime(date.Value()) + " (local)";

			break;
		}

		case OpcUaId_ByteString:
		{
			ByteString_t &sVal = static_cast<ByteString_t &>(*dataValue->Value());

			if (sVal.Data() != NULL)
			{
				char *ch = (char *)sVal.Data();
				std::string str(ch);

				result = str;
			}
			break;
		}

		case OpcUaId_Byte:
		{
			result = "Byte";
			break;
		}

		}

		return result;
	}



	static std::string GetLocalTime(int64_t date_time)
	{

		int64_t file_time_s = date_time / SCALE_TO_S;
		int64_t linux_time_s = file_time_s - EPOCH_DIFF;
		//int milliseconds = (date_time % SCALE_TO_S) / 10000LL;

		struct timeval time_of_day;
		time_of_day.tv_sec = static_cast<long>(linux_time_s);

#ifdef _WIN32
		time_t t = time_of_day.tv_sec;
		struct tm* time = new tm();

		localtime_s(time, &t);

#elif defined __linux
		struct tm* time = localtime(&time_of_day.tv_sec);
#endif

		char time_string[20];
		strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", time);

#ifdef _WIN32
		delete time;
#endif

		std::string result(time_string);
		return result;
	}

};


#endif
