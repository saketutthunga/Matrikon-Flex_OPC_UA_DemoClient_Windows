#ifndef CONSOLE_STATUSCODES_H
#define CONSOLE_STATUSCODES_H

#include "helper_t.h"

class StatusCodes {

private:
	static std::string GetStatusString(Status_t status)
	{

		if (status == OpcUa_Good)// 0
			return "No errors occurred";

		if (status == OpcUa_BadUnexpectedError) //0x80010000
			return "An unexpected error occurred";

		if (status == OpcUa_BadInternalError) //0x80020000
			return "An internal error occurred as a result of a programming or configuration error";

		if (status == OpcUa_BadOutOfMemory) //0x80030000
			return "Not enough memory to complete the operation";

		if (status == OpcUa_BadResourceUnavailable) //0x80040000
			return "An operating system resource is not available";

		if (status == OpcUa_BadCommunicationError) //0x80050000
			return "A low level communication error occurred";

		if (status == OpcUa_BadEncodingError) //0x80060000
			return "Encoding halted because of invalid data in the objects being serialized";

		if (status == OpcUa_BadDecodingError) //0x80070000
			return "Decoding halted because of invalid data in the stream";

		if (status == OpcUa_BadEncodingLimitsExceeded) //0x80080000
			return "The message encoding/decoding limits imposed by the stack have been exceeded";

		if (status == OpcUa_BadRequestTooLarge) //0x80B80000
			return "The request message size exceeds limits set by the server";

		if (status == OpcUa_BadResponseTooLarge) //0x80B90000
			return "The response message size exceeds limits set by the client";

		if (status == OpcUa_BadUnknownResponse) //0x80090000
			return "An unrecognized response was received from the server";

		if (status == OpcUa_BadTimeout) //0x800A0000
			return "The operation timed out";

		if (status == OpcUa_BadServiceUnsupported) //0x800B0000
			return "The server does not support the requested service";

		if (status == OpcUa_BadShutdown) //0x800C0000
			return "The operation was cancelled because the application is shutting down";

		if (status == OpcUa_BadServerNotConnected) //0x800D0000
			return "The operation could not complete because the client is not connected to the server";

		if (status == OpcUa_BadServerHalted) //0x800E0000
			return "The server has stopped and cannot process any requests";

		if (status == OpcUa_BadNothingToDo) //0x800F0000
			return "There was nothing to do because the client passed a list of operations with no elements";

		if (status == OpcUa_BadTooManyOperations) //0x80100000
			return "The request could not be processed because it specified too many operations";

		if (status == OpcUa_BadDataTypeIdUnknown) //0x80110000
			return "The extension object cannot be (de)serialized because the data type id is not recognized";

		if (status == OpcUa_BadCertificateInvalid) //0x80120000
			return "The certificate provided as a parameter is not valid";

		if (status == OpcUa_BadSecurityChecksFailed) //0x80130000
			return "An error occurred verifying security";

		if (status == OpcUa_BadCertificateTimeInvalid) //0x80140000
			return "The Certificate has expired or is not yet valid";

		if (status == OpcUa_BadCertificateIssuerTimeInvalid) //0x80150000
			return "An Issuer Certificate has expired or is not yet valid";

		if (status == OpcUa_BadCertificateHostNameInvalid) //0x80160000
			return "The HostName used to connect to a Server does not match a HostName in the Certificate";

		if (status == OpcUa_BadCertificateUriInvalid) //0x80170000
			return "The URI specified in the ApplicationDescription does not match the URI in the Certificate";

		if (status == OpcUa_BadCertificateUseNotAllowed) //0x80180000
			return "The Certificate may not be used for the requested operation";

		if (status == OpcUa_BadCertificateIssuerUseNotAllowed) //0x80190000
			return "The Issuer Certificate may not be used for the requested operation";

		if (status == OpcUa_BadCertificateUntrusted) //0x801A0000
			return "The Certificate is not trusted";

		if (status == OpcUa_BadCertificateRevocationUnknown) //0x801B0000
			return "It was not possible to determine if the Certificate has been revoked";

		if (status == OpcUa_BadCertificateIssuerRevocationUnknown) //0x801C0000
			return "It was not possible to determine if the Issuer Certificate has been revoked";

		if (status == OpcUa_BadCertificateRevoked) //0x801D0000
			return "The Certificate has been revoked";

		if (status == OpcUa_BadCertificateIssuerRevoked) //0x801E0000
			return "The Issuer Certificate has been revoked";

		if (status == OpcUa_BadUserAccessDenied) //0x801F0000
			return "User does not have permission to perform the requested operation";

		if (status == OpcUa_BadIdentityTokenInvalid) //0x80200000
			return "The user identity token is not valid";

		if (status == OpcUa_BadIdentityTokenRejected) //0x80210000
			return "The user identity token is valid but the server has rejected it";

		if (status == OpcUa_BadSecureChannelIdInvalid) //0x80220000
			return "The specified secure channel is not longer valid";

		if (status == OpcUa_BadInvalidTimestamp) //0x80230000
			return "The timestamp is outside the range allowed by the server";

		if (status == OpcUa_BadNonceInvalid) //0x80240000
			return "The nonce does appear to be not a random value or it is not the correct length";

		if (status == OpcUa_BadSessionIdInvalid) //0x80250000
			return "The session id is not valid";

		if (status == OpcUa_BadSessionClosed) //0x80260000
			return "The session was closed by the client";

		if (status == OpcUa_BadSessionNotActivated) //0x80270000
			return "The session cannot be used because ActivateSession has not been called";

		if (status == OpcUa_BadSubscriptionIdInvalid) //0x80280000
			return "The subscription id is not valid";

		if (status == OpcUa_BadRequestHeaderInvalid) //0x802A0000
			return "The header for the request is missing or invalid";

		if (status == OpcUa_BadTimestampsToReturnInvalid) //0x802B0000
			return "The timestamps to return parameter is invalid";

		if (status == OpcUa_BadRequestCancelledByClient) //0x802C0000
			return "The request was cancelled by the client";

		if (status == OpcUa_GoodSubscriptionTransferred) //0x002D0000
			return "The subscription was transferred to another session";

		if (status == OpcUa_GoodCompletesAsynchronously) //0x002E0000
			return "The processing will complete asynchronously";

		if (status == OpcUa_GoodOverload) //0x002F0000
			return "Sampling has slowed down due to resource limitations";

		if (status == OpcUa_GoodClamped) //0x00300000
			return "The value written was accepted but was clamped";

		if (status == OpcUa_BadNoCommunication) //0x80310000
			return "Communication with the data source is defined, but not established, and there is no last known value available";

		if (status == OpcUa_BadWaitingForInitialData) //0x80320000
			return "Waiting for the server to obtain values from the underlying data source";

		if (status == OpcUa_BadNodeIdInvalid) //0x80330000
			return "The syntax of the node id is not valid";

		if (status == OpcUa_BadNodeIdUnknown) //0x80340000
			return "The node id refers to a node that does not exist in the server address space";

		if (status == OpcUa_BadAttributeIdInvalid) //0x80350000
			return "The attribute is not supported for the specified Node";

		if (status == OpcUa_BadIndexRangeInvalid) //0x80360000
			return "The syntax of the index range parameter is invalid";

		if (status == OpcUa_BadIndexRangeNoData) //0x80370000
			return "No data exists within the range of indexes specified";

		if (status == OpcUa_BadDataEncodingInvalid) //0x80380000
			return "The data encoding is invalid";

		if (status == OpcUa_BadDataEncodingUnsupported) //0x80390000
			return "The server does not support the requested data encoding for the node";

		if (status == OpcUa_BadNotReadable) //0x803A0000
			return "The access level does not allow reading or subscribing to the Node";

		if (status == OpcUa_BadNotWritable) //0x803B0000
			return "The access level does not allow writing to the Node";

		if (status == OpcUa_BadOutOfRange) //0x803C0000
			return "The value was out of range";

		if (status == OpcUa_BadNotSupported) //0x803D0000
			return "The requested operation is not supported";

		if (status == OpcUa_BadNotFound) //0x803E0000
			return "A requested item was not found or a search operation ended without success";

		if (status == OpcUa_BadObjectDeleted) //0x803F0000
			return "The object cannot be used because it has been deleted";

		if (status == OpcUa_BadNotImplemented) //0x80400000
			return "Requested operation is not implemented";

		if (status == OpcUa_BadMonitoringModeInvalid) //0x80410000
			return "The monitoring mode is invalid";

		if (status == OpcUa_BadMonitoredItemIdInvalid) //0x80420000
			return "The monitoring item id does not refer to a valid monitored item";

		if (status == OpcUa_BadMonitoredItemFilterInvalid) //0x80430000
			return "The monitored item filter parameter is not valid";

		if (status == OpcUa_BadMonitoredItemFilterUnsupported) //0x80440000
			return "The server does not support the requested monitored item filter";

		if (status == OpcUa_BadFilterNotAllowed) //0x80450000
			return "A monitoring filter cannot be used in combination with the attribute specified";

		if (status == OpcUa_BadStructureMissing) //0x80460000
			return "A mandadatory structured parameter was missing or null";

		if (status == OpcUa_BadEventFilterInvalid) //0x80470000
			return "The event filter is not valid";

		if (status == OpcUa_BadContentFilterInvalid) //0x80480000
			return "The content filter is not valid";

		if (status == OpcUa_BadFilterOperatorInvalid) //0x80C10000
			return "An unregognized operator was provided in a filter";

		if (status == OpcUa_BadFilterOperatorUnsupported) //0x80C20000
			return "A valid operator was provided, but the server does not provide support for this filter operator";

		if (status == OpcUa_BadFilterOperandCountMismatch) //0x80C30000
			return "The number of operands provided for the filter operator was less then expected for the operand provided";

		if (status == OpcUa_BadFilterOperandInvalid) //0x80490000
			return "The operand used in a content filter is not valid";

		if (status == OpcUa_BadFilterElementInvalid) //0x80C40000
			return "The referenced element is not a valid element in the content filter";

		if (status == OpcUa_BadFilterLiteralInvalid) //0x80C50000
			return "The referenced literal is not a valid value";

		if (status == OpcUa_BadContinuationPointInvalid) //0x804A0000
			return "The continuation point provide is longer valid";

		if (status == OpcUa_BadNoContinuationPoints) //0x804B0000
			return "The operation could not be processed because all continuation points have been allocated";

		if (status == OpcUa_BadReferenceTypeIdInvalid) //0x804C0000
			return "The operation could not be processed because all continuation points have been allocated";

		if (status == OpcUa_BadBrowseDirectionInvalid) //0x804D0000
			return "The browse direction is not valid";

		if (status == OpcUa_BadNodeNotInView) //0x804E0000
			return "	The node is not part of the view";

		if (status == OpcUa_BadServerUriInvalid) //0x804F0000
			return "The ServerUri is not a valid URI";

		if (status == OpcUa_BadServerNameMissing) //0x80500000
			return "No ServerName was specified";

		if (status == OpcUa_BadDiscoveryUrlMissing) //0x80510000
			return "No DiscoveryUrl was specified";

		if (status == OpcUa_BadSempahoreFileMissing) //0x80520000
			return "The semaphore file specified by the client is not valid";

		if (status == OpcUa_BadRequestTypeInvalid) //0x80530000
			return "The security token request type is not valid";

		if (status == OpcUa_BadSecurityModeRejected) //0x80540000
			return "The security mode does not meet the requirements set by the Server";

		if (status == OpcUa_BadSecurityPolicyRejected) //0x80550000
			return "The security policy does not meet the requirements set by the Server";

		if (status == OpcUa_BadTooManySessions) //0x80560000
			return "The server has reached its maximum number of sessions";

		if (status == OpcUa_BadUserSignatureInvalid) //0x80570000
			return "The user token signature is missing or invalid";

		if (status == OpcUa_BadApplicationSignatureInvalid) //0x80580000
			return "The signature generated with the client certificate is missing or invalid";

		if (status == OpcUa_BadNoValidCertificates) //0x80590000
			return "The client did not provide at least one software certificate that is valid and meets the profile requirements for the server";

		if (status == OpcUa_BadIdentityChangeNotSupported) //0x80C60000
			return "The Server does not support changing the user identity assigned to the session";

		if (status == OpcUa_BadRequestCancelledByRequest) //0x805A0000
			return "The request was cancelled by the client with the Cancel service";

		if (status == OpcUa_BadParentNodeIdInvalid) //0x805B0000
			return "The parent node id does not to refer to a valid node";

		if (status == OpcUa_BadReferenceNotAllowed) //0x805C0000
			return "The reference could not be created because it violates constraints imposed by the data model";

		if (status == OpcUa_BadNodeIdRejected) //0x805D0000
			return "The requested node id was reject because it was either invalid or server does not allow node ids to be specified by the client";

		if (status == OpcUa_BadNodeIdExists) //0x805E0000
			return "The requested node id is already used by another node";

		if (status == OpcUa_BadNodeClassInvalid) //0x805F0000
			return "The node class is not valid";

		if (status == OpcUa_BadBrowseNameInvalid) //0x80600000
			return "The browse name is invalid";

		if (status == OpcUa_BadBrowseNameDuplicated) //0x80610000
			return "The browse name is not unique among nodes that share the same relationship with the parent";

		if (status == OpcUa_BadNodeAttributesInvalid) //0x80620000
			return "The node attributes are not valid for the node class";

		if (status == OpcUa_BadTypeDefinitionInvalid) //0x80630000
			return "The type definition node id does not reference an appropriate type node";

		if (status == OpcUa_BadSourceNodeIdInvalid) //0x80640000
			return "The source node id does reference a valid node";

		if (status == OpcUa_BadTargetNodeIdInvalid) //0x80650000
			return "The target node id does reference a valid node";

		if (status == OpcUa_BadDuplicateReferenceNotAllowed) //0x80660000
			return "The reference type between the nodes is already defined";

		if (status == OpcUa_BadInvalidSelfReference) //0x80670000
			return "The server does not allow this type of self reference on this node";

		if (status == OpcUa_BadReferenceLocalOnly) //0x80680000
			return "The reference type is not valid for a reference to a remote server";

		if (status == OpcUa_BadNoDeleteRights) //0x80690000
			return "The server will not allow the node to be deleted";

		if (status == OpcUa_UncertainReferenceNotDeleted) //0x40BC0000
			return "The server was not able to delete all target references";

		if (status == OpcUa_BadServerIndexInvalid) //0x806A0000
			return "The server index is not valid";

		if (status == OpcUa_BadViewIdUnknown) //0x806B0000
			return "The view id does not refer to a valid view node";

		if (status == OpcUa_BadViewTimestampInvalid) //0x80C90000
			return "The view timestamp is not available or not supported";

		if (status == OpcUa_BadViewParameterMismatch) //0x80CA0000
			return "The view parameters are not consistent withe each other";

		if (status == OpcUa_BadViewVersionInvalid) //0x80CB0000
			return "The view version is not available or not supported";

		if (status == OpcUa_UncertainNotAllNodesAvailable) //0x40C00000
			return "The list of references may not be complete because the underlying system is not available";

		if (status == OpcUa_GoodResultsMayBeIncomplete) //0x00BA0000
			return "The server should have followed a reference to a node in a remote server but did not; The result set may be incomplete";

		if (status == OpcUa_BadNotTypeDefinition) //0x80C80000
			return "The provided Nodeid was not a type definition nodeid";

		if (status == OpcUa_UncertainReferenceOutOfServer) //0x406C0000
			return "One of the references to follow in the relative path references to a node in the address space in another server";

		if (status == OpcUa_BadTooManyMatches) //0x806D0000
			return "The requested operation has too many matches toreturn";

		if (status == OpcUa_BadQueryTooComplex) //0x806E0000
			return "The requested operation requires too many resources in the server";

		if (status == OpcUa_BadNoMatch) //0x806F0000
			return "The requested operation has no match toreturn";

		if (status == OpcUa_BadMaxAgeInvalid) //0x80700000
			return "The max age parameter is invalid";

		if (status == OpcUa_BadHistoryOperationInvalid) //0x80710000
			return "The history details parameter is not valid";

		if (status == OpcUa_BadHistoryOperationUnsupported) //0x80720000
			return "The server does not support the requested operation";

		if (status == OpcUa_BadInvalidTimestampArgument) //0x80BD0000
			return "The defined timestamp to return was invalid";

		if (status == OpcUa_BadWriteNotSupported) //0x80730000
			return "The server does support writing the combination of value, status and timestamps provided";

		if (status == OpcUa_BadTypeMismatch) //0x80740000
			return "The value supplied for the attribute is not of the same type as the attribute's value";

		if (status == OpcUa_BadMethodInvalid) //0x80750000
			return "The method id does not refer to a method for the specified object";

		if (status == OpcUa_BadArgumentsMissing) //0x80760000
			return "The client did not specify all of the input arguments for the method";

		if (status == OpcUa_BadTooManySubscriptions) //0x80770000
			return "The server has reached its  maximum number of subscriptions";

		if (status == OpcUa_BadTooManyMonitoredItems) //0x80DB0000
			return "The server has reached its  maximum number of subscriptions";

		if (status == OpcUa_BadTooManyPublishRequests) //0x80780000
			return "The server has reached the maximum number of queued publish requests";

		if (status == OpcUa_BadNoSubscription) //0x80790000
			return "There is no subscription available for this session";

		if (status == OpcUa_BadSequenceNumberUnknown) //0x807A0000
			return "The sequence number is unknown to the server";

		if (status == OpcUa_BadMessageNotAvailable) //0x807B0000
			return "The requested notification message is no longer available";

		if (status == OpcUa_BadInsufficientClientProfile) //0x807C0000
			return "The Client of the current Session does not support one or more Profiles that are necessary for the Subscription";

		if (status == OpcUa_BadStateNotActive) //0x80BF0000
			return "The sub-state machine is not currently active";

		if (status == OpcUa_BadTcpServerTooBusy) //0x807D0000
			return "The server cannot process the request because it is too busy";

		if (status == OpcUa_BadTcpMessageTypeInvalid) //0x807E0000
			return "The type of the message specified in the header invalid";

		if (status == OpcUa_BadTcpSecureChannelUnknown) //0x807F0000
			return "The SecureChannelId and/or TokenId are not currently in use";

		if (status == OpcUa_BadTcpMessageTooLarge) //0x80800000
			return "The size of the message specified in the header is too large";

		if (status == OpcUa_BadTcpNotEnoughResources) //0x80810000
			return "There are not enough resources to process the request";

		if (status == OpcUa_BadTcpInternalError) //0x80820000
			return "An internal error occurred";

		if (status == OpcUa_BadTcpEndpointUrlInvalid) //0x80830000
			return "The Server does not recognize the QueryString specified";

		if (status == OpcUa_BadRequestInterrupted) //0x80840000
			return "The request could not be sent because of a network interruption";

		if (status == OpcUa_BadRequestTimeout) //0x80850000
			return "Timeout occurred while processing the request";

		if (status == OpcUa_BadSecureChannelClosed) //0x80860000
			return "The secure channel has been closed";

		if (status == OpcUa_BadSecureChannelTokenUnknown) //0x80870000
			return "The token has expired or is not recognized";

		if (status == OpcUa_BadSequenceNumberInvalid) //0x80880000
			return "The sequence number is not valid";

		if (status == OpcUa_BadProtocolVersionUnsupported) //0x80BE0000
			return "The applications do not have compatible protocol versions";

		if (status == OpcUa_BadConfigurationError) //0x80890000
			return "There is a problem with the configuration that affects the usefulness of the value";

		if (status == OpcUa_BadNotConnected) //0x808A0000
			return "The variable should receive its value from another variable, but has never been configured to do so";

		if (status == OpcUa_BadDeviceFailure) //0x808B0000
			return "There has been a failure in the device/data source that generates the value that has affected the value";

		if (status == OpcUa_BadSensorFailure) //0x808C0000
			return "There has been a failure in the sensor from which the value is derived by the device/data source";

		if (status == OpcUa_BadOutOfService) //0x808D0000
			return "The source of the data is not operational";

		if (status == OpcUa_BadDeadbandFilterInvalid) //0x808E0000
			return "The deadband filter is not valid";

		if (status == OpcUa_UncertainNoCommunicationLastUsableValue) //0x408F0000
			return "Communication to the data source has failed; The variable value is the last value that had a good quality";

		if (status == OpcUa_UncertainLastUsableValue) //0x40900000
			return "Whatever was updating this value has stopped doing so";

		if (status == OpcUa_UncertainSubstituteValue) //0x40910000
			return "The value is an operational value that was manually overwritten";

		if (status == OpcUa_UncertainInitialValue) //0x40920000
			return "The value is an initial value for a variable that normally receives its value from another variable";

		if (status == OpcUa_UncertainSensorNotAccurate) //0x40930000
			return "The value is at one of the sensor limits";

		if (status == OpcUa_UncertainEngineeringUnitsExceeded) //0x40940000
			return "The value is outside of the range of values defined for this parameter";

		if (status == OpcUa_UncertainSubNormal) //0x40950000
			return "The value is derived from multiple sources and has less than the required number of Good sources";

		if (status == OpcUa_GoodLocalOverride) //0x00960000
			return "The value has been overridden";

		if (status == OpcUa_BadRefreshInProgress) //0x80970000
			return "This Condition refresh failed, a Condition refresh operation is already in progress";

		if (status == OpcUa_BadConditionAlreadyDisabled) //0x80980000
			return "This condition has already been disabled";

		if (status == OpcUa_BadConditionAlreadyEnabled) //0x80CC0000
			return "This condition has already been enabled";

		if (status == OpcUa_BadConditionDisabled) //0x80990000
			return "Property not available, this condition is disabled";

		if (status == OpcUa_BadEventIdUnknown) //0x809A0000
			return "The specified event id if not recognized";

		if (status == OpcUa_BadEventNotAcknowledgeable) //0x80BB0000
			return "The event cannot be acknowledged";

		if (status == OpcUa_BadDialogNotActive) //0x80CD0000
			return "The dialog condition is not active";

		if (status == OpcUa_BadDialogResponseInvalid) //0x80CE0000
			return "The response is not valid for the dialog";

		if (status == OpcUa_BadConditionBranchAlreadyAcked) //0x80CF0000
			return "The condition branch has already been acknowledged";

		if (status == OpcUa_BadConditionBranchAlreadyConfirmed) //0x80D00000
			return "The condition branch has already been confirmed";

		if (status == OpcUa_BadConditionAlreadyShelved) //0x80D10000
			return "The condition has already been shelved";

		if (status == OpcUa_BadConditionNotShelved) //0x80D20000
			return "The condition is not currently shelved";

		if (status == OpcUa_BadShelvingTimeOutOfRange) //0x80D30000
			return "The shelving time not within an acceptable range";

		if (status == OpcUa_BadNoData) //0x809B0000
			return "No data exists for the requested time range or event filter";

		if (status == OpcUa_BadNoBound) //0x809C0000
			return "No data found to provide upper or lower bound value";

		if (status == OpcUa_BadDataLost) //0x809D0000
			return "Data is missing due to collection started/stopped/lost";

		if (status == OpcUa_BadDataUnavailable) //0x809E0000
			return "Expected data is unavailable for the requested time range due to an un-mounted volume, an off-line archive or tape, or similar reason for temporary unavailability";

		if (status == OpcUa_BadEntryExists) //0x809F0000
			return "The data or event was not successfully inserted because a matching entry exists";

		if (status == OpcUa_BadNoEntryExists) //0x80A00000
			return "The data or event was not successfully updated because no matching entry exists";

		if (status == OpcUa_BadTimestampNotSupported) //0x80A10000
			return "The client requested history using a timestamp format the server does not support (ie., requested ServerTimestamp when server only supports SourceTimestamp)";

		if (status == OpcUa_GoodEntryInserted) //0x00A20000
			return "The data or event was successfully inserted into the historical database";

		if (status == OpcUa_GoodEntryReplaced) //0x00A30000
			return "The data or event field was successfully replaced in the historical database";

		if (status == OpcUa_UncertainDataSubNormal) //0x40A40000
			return "The value is derived from multiple values and has less than the required number of Good values";

		if (status == OpcUa_GoodNoData) //0x00A50000
			return "No data exists for the requested time range or event filter";

		if (status == OpcUa_GoodMoreData) //0x00A60000
			return "The data or event field was successfully replaced in the historical database";

		if (status == OpcUa_GoodCommunicationEvent) //0x00A70000
			return "The communication layer has raised an event";

		if (status == OpcUa_GoodShutdownEvent) //0x00A80000
			return "The system is shutting down";

		if (status == OpcUa_GoodCallAgain) //0x00A90000
			return "The operation is not finished and needs to be called again";

		if (status == OpcUa_GoodNonCriticalTimeout) //0x00AA0000
			return "A non-critical timeout occurred";

		if (status == OpcUa_BadInvalidArgument) //0x80AB0000
			return "One or more arguments are invalid";

		if (status == OpcUa_BadConnectionRejected) //0x80AC0000
			return "Could not establish a network connection to remote server";

		if (status == OpcUa_BadDisconnect) //0x80AD0000
			return "The server has disconnected from the client";

		if (status == OpcUa_BadConnectionClosed) //0x80AE0000
			return "The network connection has been closed";

		if (status == OpcUa_BadInvalidState) //0x80AF0000
			return "The operation cannot be completed because the object is closed, uninitialized or in some other invalid state";

		if (status == OpcUa_BadEndOfStream) //0x80B00000
			return "Cannot move beyond end of the stream";

		if (status == OpcUa_BadNoDataAvailable) //0x80B10000
			return "No data is currently available for reading from a non-blocking stream";

		if (status == OpcUa_BadWaitingForResponse) //0x80B20000
			return "The asynchronous operation is waiting for a response";

		if (status == OpcUa_BadOperationAbandoned) //0x80B30000
			return "The asynchronous operation was abandoned by the caller";

		if (status == OpcUa_BadExpectedStreamToBlock) //0x80B40000
			return "The stream did notreturn all data requested (possibly because it is a non-blocking stream)";

		if (status == OpcUa_BadWouldBlock) //0x80B50000
			return "Non blocking behaviour is required and the operation would block";

		if (status == OpcUa_BadSyntaxError) //0x80B60000
			return "A value had an invalid syntax";

		if (status == OpcUa_BadMaxConnectionsReached) //0x80B70000
			return "The operation could not be finished because all available connections are in use";


		return "No complaint.";
	}


public:
	static void PrintStatusError(std::string title, Status_t status)
	{
		printf("[Error: %s]\n%s\n\nStatus Code:0x%x", title.c_str(), GetStatusString(status).c_str(), status.Value());
		helper::PauseScreen();
	}
};
#endif
