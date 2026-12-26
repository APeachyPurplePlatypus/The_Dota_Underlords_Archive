// src: RTTI (all 72 unbound GCSDK::CProtoBufMsg<T> scalar deleting dtors across client.dll [50] + server.dll [22]);
//      disasm server.dll:0x372940 (95 B; skips already-linked on-recipe server.dll:0x372940).
// Canonical recipe: area=protobuf_gen (14.29.30037, --profile valve, /Ob3, /Iwork/include;
//      matches match_schema.py classify_area rule for CProtoBufMsg symbols).

#include "source2/gcsdk_protobufmsg.h"

class CMsgClientToGCUnpackBundleResponse { public: virtual ~CMsgClientToGCUnpackBundleResponse(); };
class CMsgClientToGCUnpackBundle { public: virtual ~CMsgClientToGCUnpackBundle(); };
class CMsgGCStorePurchaseCancelResponse { public: virtual ~CMsgGCStorePurchaseCancelResponse(); };
class CMsgGCStorePurchaseCancel { public: virtual ~CMsgGCStorePurchaseCancel(); };
class CMsgGCStorePurchaseFinalizeResponse { public: virtual ~CMsgGCStorePurchaseFinalizeResponse(); };
class CMsgGCStorePurchaseFinalize { public: virtual ~CMsgGCStorePurchaseFinalize(); };
class CMsgGCStorePurchaseInitResponse { public: virtual ~CMsgGCStorePurchaseInitResponse(); };
class CMsgGCStorePurchaseInit { public: virtual ~CMsgGCStorePurchaseInit(); };
class CMsgGCToClientMatchmakingStopped { public: virtual ~CMsgGCToClientMatchmakingStopped(); };
class CMsgGCToClientDevMMStatus { public: virtual ~CMsgGCToClientDevMMStatus(); };
class CMsgGCToClientAcquireRegionModeInfo { public: virtual ~CMsgGCToClientAcquireRegionModeInfo(); };
class CMsgGCToClientDurationControlWarning { public: virtual ~CMsgGCToClientDurationControlWarning(); };
class CMsgGCToClientEventInfo { public: virtual ~CMsgGCToClientEventInfo(); };
class CMsgClientToGCPartyAction { public: virtual ~CMsgClientToGCPartyAction(); };
class CMsgGCToClientPartyEvent { public: virtual ~CMsgGCToClientPartyEvent(); };
class CMsgGCClientVersionUpdated { public: virtual ~CMsgGCClientVersionUpdated(); };
class CMsgClientWelcome { public: virtual ~CMsgClientWelcome(); };
class CMsgGCToClientUpdateConsoleCommands { public: virtual ~CMsgGCToClientUpdateConsoleCommands(); };
class CMsgGCToClientSDRTicket { public: virtual ~CMsgGCToClientSDRTicket(); };
class CMsgGCToClientCurrencyPricePoints { public: virtual ~CMsgGCToClientCurrencyPricePoints(); };
class CMsgGCToClientGameModifiersUpdated { public: virtual ~CMsgGCToClientGameModifiersUpdated(); };
class CMsgGCToClientCanRejoinParty { public: virtual ~CMsgGCToClientCanRejoinParty(); };
class CMsgGCItemEditorReleaseReservationResponse { public: virtual ~CMsgGCItemEditorReleaseReservationResponse(); };
class CMsgGCItemEditorReleaseReservation { public: virtual ~CMsgGCItemEditorReleaseReservation(); };
class CMsgGCItemEditorReserveItemDefResponse { public: virtual ~CMsgGCItemEditorReserveItemDefResponse(); };
class CMsgGCItemEditorReserveItemDef { public: virtual ~CMsgGCItemEditorReserveItemDef(); };
class CMsgGCItemEditorReservationsResponse { public: virtual ~CMsgGCItemEditorReservationsResponse(); };
class CMsgGCItemEditorReservationsRequest { public: virtual ~CMsgGCItemEditorReservationsRequest(); };
class CMsgUpdateItemSchema { public: virtual ~CMsgUpdateItemSchema(); };
class CMsgClientToGCLookupAccountName { public: virtual ~CMsgClientToGCLookupAccountName(); };
class CMsgClientToGCLookupAccountNameResponse { public: virtual ~CMsgClientToGCLookupAccountNameResponse(); };
class CMsgGCSetItemPosition { public: virtual ~CMsgGCSetItemPosition(); };
class CMsgSortItems { public: virtual ~CMsgSortItems(); };
class CMsgConVarValue { public: virtual ~CMsgConVarValue(); };
class CMsgReplicateConVars { public: virtual ~CMsgReplicateConVars(); };
class CMsgGCToClientPollFileResponse { public: virtual ~CMsgGCToClientPollFileResponse(); };
class CMsgGCToClientPollFileRequest { public: virtual ~CMsgGCToClientPollFileRequest(); };
class CMsgClientToGCUnlockCrate { public: virtual ~CMsgClientToGCUnlockCrate(); };
class CGCMsgCompressedMsgToClient { public: virtual ~CGCMsgCompressedMsgToClient(); };
class CMsgClientHello { public: virtual ~CMsgClientHello(); };
class CMsgConnectionStatus { public: virtual ~CMsgConnectionStatus(); };
class CMsgGCClientPing { public: virtual ~CMsgGCClientPing(); };
class CMsgGCToClientPollConvarRequest { public: virtual ~CMsgGCToClientPollConvarRequest(); };
class CMsgGCToClientPollConvarResponse { public: virtual ~CMsgGCToClientPollConvarResponse(); };
class CMsgSOCacheSubscribed { public: virtual ~CMsgSOCacheSubscribed(); };
class CMsgSOCacheSubscribedUpToDate { public: virtual ~CMsgSOCacheSubscribedUpToDate(); };
class CMsgSOCacheSubscriptionRefresh { public: virtual ~CMsgSOCacheSubscriptionRefresh(); };
class CMsgSOCacheUnsubscribed { public: virtual ~CMsgSOCacheUnsubscribed(); };
class CMsgSOMultipleObjects { public: virtual ~CMsgSOMultipleObjects(); };
class CMsgSOSingleObject { public: virtual ~CMsgSOSingleObject(); };
class CMsgClientWelcome_Server { public: virtual ~CMsgClientWelcome_Server(); };
class CMsgGCServerVersionUpdated { public: virtual ~CMsgGCServerVersionUpdated(); };
class CMsgGCToServerRequestPing { public: virtual ~CMsgGCToServerRequestPing(); };
class CMsgGCToServerAllocateForMatch { public: virtual ~CMsgGCToServerAllocateForMatch(); };
class CMsgGCToServerAllocateForMatchResponse { public: virtual ~CMsgGCToServerAllocateForMatchResponse(); };
class CMsgGCToServerCancelAllocateForMatch { public: virtual ~CMsgGCToServerCancelAllocateForMatch(); };
class CMsgGCToServerAddSpectator { public: virtual ~CMsgGCToServerAddSpectator(); };
class CMsgGCToServerAddSpectatorResponse { public: virtual ~CMsgGCToServerAddSpectatorResponse(); };

namespace GCSDK {
template class CProtoBufMsg<CMsgClientToGCUnpackBundleResponse>; // src: RTTI (client.dll:0x121200)
template class CProtoBufMsg<CMsgClientToGCUnpackBundle>; // src: RTTI (client.dll:0x121260)
template class CProtoBufMsg<CMsgGCStorePurchaseCancelResponse>; // src: RTTI (client.dll:0x1212c0)
template class CProtoBufMsg<CMsgGCStorePurchaseCancel>; // src: RTTI (client.dll:0x121320)
template class CProtoBufMsg<CMsgGCStorePurchaseFinalizeResponse>; // src: RTTI (client.dll:0x121380)
template class CProtoBufMsg<CMsgGCStorePurchaseFinalize>; // src: RTTI (client.dll:0x1213e0)
template class CProtoBufMsg<CMsgGCStorePurchaseInitResponse>; // src: RTTI (client.dll:0x121440)
template class CProtoBufMsg<CMsgGCStorePurchaseInit>; // src: RTTI (client.dll:0x1214a0)
template class CProtoBufMsg<CMsgGCToClientMatchmakingStopped>; // src: RTTI (client.dll:0x121740)
template class CProtoBufMsg<CMsgGCToClientDevMMStatus>; // src: RTTI (client.dll:0x1217a0)
template class CProtoBufMsg<CMsgGCToClientAcquireRegionModeInfo>; // src: RTTI (client.dll:0x121800)
template class CProtoBufMsg<CMsgGCToClientDurationControlWarning>; // src: RTTI (client.dll:0x121860)
template class CProtoBufMsg<CMsgGCToClientEventInfo>; // src: RTTI (client.dll:0x1218c0)
template class CProtoBufMsg<CMsgClientToGCPartyAction>; // src: RTTI (client.dll:0x1b5a90)
template class CProtoBufMsg<CMsgGCToClientPartyEvent>; // src: RTTI (client.dll:0x1b5af0)
template class CProtoBufMsg<CMsgGCClientVersionUpdated>; // src: RTTI (client.dll:0x660cb0)
template class CProtoBufMsg<CMsgClientWelcome>; // src: RTTI (client.dll:0x660d10, server.dll:0xb43000)
template class CProtoBufMsg<CMsgGCToClientUpdateConsoleCommands>; // src: RTTI (client.dll:0x660d70)
template class CProtoBufMsg<CMsgGCToClientSDRTicket>; // src: RTTI (client.dll:0x661120)
template class CProtoBufMsg<CMsgGCToClientCurrencyPricePoints>; // src: RTTI (client.dll:0x661180)
template class CProtoBufMsg<CMsgGCToClientGameModifiersUpdated>; // src: RTTI (client.dll:0x6611e0)
template class CProtoBufMsg<CMsgGCToClientCanRejoinParty>; // src: RTTI (client.dll:0x661240)
template class CProtoBufMsg<CMsgGCItemEditorReleaseReservationResponse>; // src: RTTI (client.dll:0x6d46c0)
template class CProtoBufMsg<CMsgGCItemEditorReleaseReservation>; // src: RTTI (client.dll:0x6d4720)
template class CProtoBufMsg<CMsgGCItemEditorReserveItemDefResponse>; // src: RTTI (client.dll:0x6d4780)
template class CProtoBufMsg<CMsgGCItemEditorReserveItemDef>; // src: RTTI (client.dll:0x6d47e0)
template class CProtoBufMsg<CMsgGCItemEditorReservationsResponse>; // src: RTTI (client.dll:0x6d4840)
template class CProtoBufMsg<CMsgGCItemEditorReservationsRequest>; // src: RTTI (client.dll:0x6d48a0)
template class CProtoBufMsg<CMsgUpdateItemSchema>; // src: RTTI (client.dll:0x920a40, server.dll:0x9ca720)
template class CProtoBufMsg<CMsgClientToGCLookupAccountName>; // src: RTTI (client.dll:0x920aa0)
template class CProtoBufMsg<CMsgClientToGCLookupAccountNameResponse>; // src: RTTI (client.dll:0x920b00)
template class CProtoBufMsg<CMsgGCSetItemPosition>; // src: RTTI (client.dll:0x920b60)
template class CProtoBufMsg<CMsgSortItems>; // src: RTTI (client.dll:0x920bc0)
template class CProtoBufMsg<CMsgConVarValue>; // src: RTTI (client.dll:0x938310)
template class CProtoBufMsg<CMsgReplicateConVars>; // src: RTTI (client.dll:0x938370)
template class CProtoBufMsg<CMsgGCToClientPollFileResponse>; // src: RTTI (client.dll:0x9383d0)
template class CProtoBufMsg<CMsgGCToClientPollFileRequest>; // src: RTTI (client.dll:0x938430)
template class CProtoBufMsg<CMsgClientToGCUnlockCrate>; // src: RTTI (client.dll:0x93a130)
template class CProtoBufMsg<CGCMsgCompressedMsgToClient>; // src: RTTI (client.dll:0xa8b0b0, server.dll:0xb42f40)
template class CProtoBufMsg<CMsgClientHello>; // src: RTTI (client.dll:0xa8b110, server.dll:0xb42fa0)
template class CProtoBufMsg<CMsgConnectionStatus>; // src: RTTI (client.dll:0xa8b170, server.dll:0xb43060)
template class CProtoBufMsg<CMsgGCClientPing>; // src: RTTI (client.dll:0xa8b1d0, server.dll:0xb430c0)
template class CProtoBufMsg<CMsgGCToClientPollConvarRequest>; // src: RTTI (client.dll:0xa8b230, server.dll:0xb43120)
template class CProtoBufMsg<CMsgGCToClientPollConvarResponse>; // src: RTTI (client.dll:0xa8b290, server.dll:0xb43180)
template class CProtoBufMsg<CMsgSOCacheSubscribed>; // src: RTTI (client.dll:0xa8b2f0, server.dll:0xb431e0)
template class CProtoBufMsg<CMsgSOCacheSubscribedUpToDate>; // src: RTTI (client.dll:0xa8b350, server.dll:0xb43240)
template class CProtoBufMsg<CMsgSOCacheSubscriptionRefresh>; // src: RTTI (client.dll:0xa8b3b0, server.dll:0x3729a0)
template class CProtoBufMsg<CMsgSOCacheUnsubscribed>; // src: RTTI (client.dll:0xa8b410, server.dll:0xb432a0)
template class CProtoBufMsg<CMsgSOMultipleObjects>; // src: RTTI (client.dll:0xa8b470, server.dll:0xb43300)
template class CProtoBufMsg<CMsgSOSingleObject>; // src: RTTI (client.dll:0xa8b4d0, server.dll:0xb43360)
template class CProtoBufMsg<CMsgClientWelcome_Server>; // src: RTTI (server.dll:0x372ab0)
template class CProtoBufMsg<CMsgGCServerVersionUpdated>; // src: RTTI (server.dll:0x372b10)
template class CProtoBufMsg<CMsgGCToServerRequestPing>; // src: RTTI (server.dll:0x372b70)
template class CProtoBufMsg<CMsgGCToServerAllocateForMatch>; // src: RTTI (server.dll:0x372bd0)
template class CProtoBufMsg<CMsgGCToServerAllocateForMatchResponse>; // src: RTTI (server.dll:0x372c30)
template class CProtoBufMsg<CMsgGCToServerCancelAllocateForMatch>; // src: RTTI (server.dll:0x372c90)
template class CProtoBufMsg<CMsgGCToServerAddSpectator>; // src: RTTI (server.dll:0x372cf0)
template class CProtoBufMsg<CMsgGCToServerAddSpectatorResponse>; // src: RTTI (server.dll:0x372d50)
} // namespace GCSDK
