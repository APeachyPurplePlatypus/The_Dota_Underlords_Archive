// src: RTTI (all 73 shipped GCSDK::CProtoBufMsgMemoryPool<T> scalar deleting dtors across server.dll [23] + client.dll [50]);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0x373070..0x37310c (156 B, 5 CHAININFO chunks).
// Canonical recipe: area=gcsdk (14.29.30037, --profile valve, /Iwork/include).

#include "source2/gcsdk_mempool.h"

class CMsgSOCacheSubscriptionRefresh { public: virtual ~CMsgSOCacheSubscriptionRefresh(); };
class CMsgGCToServerUpdateConsoleCommands { public: virtual ~CMsgGCToServerUpdateConsoleCommands(); };
class CMsgGCToServerAddSpectatorResponse { public: virtual ~CMsgGCToServerAddSpectatorResponse(); };
class CMsgGCToServerAddSpectator { public: virtual ~CMsgGCToServerAddSpectator(); };
class CMsgGCToServerCancelAllocateForMatch { public: virtual ~CMsgGCToServerCancelAllocateForMatch(); };
class CMsgGCToServerAllocateForMatchResponse { public: virtual ~CMsgGCToServerAllocateForMatchResponse(); };
class CMsgGCToServerAllocateForMatch { public: virtual ~CMsgGCToServerAllocateForMatch(); };
class CMsgGCToServerRequestPing { public: virtual ~CMsgGCToServerRequestPing(); };
class CMsgGCServerVersionUpdated { public: virtual ~CMsgGCServerVersionUpdated(); };
class CMsgClientWelcome_Server { public: virtual ~CMsgClientWelcome_Server(); };
class CMsgUpdateItemSchema { public: virtual ~CMsgUpdateItemSchema(); };
class CGCMsgCompressedMsgToClient { public: virtual ~CGCMsgCompressedMsgToClient(); };
class CMsgClientHello { public: virtual ~CMsgClientHello(); };
class CMsgClientWelcome { public: virtual ~CMsgClientWelcome(); };
class CMsgConnectionStatus { public: virtual ~CMsgConnectionStatus(); };
class CMsgGCClientPing { public: virtual ~CMsgGCClientPing(); };
class CMsgGCToClientPollConvarRequest { public: virtual ~CMsgGCToClientPollConvarRequest(); };
class CMsgGCToClientPollConvarResponse { public: virtual ~CMsgGCToClientPollConvarResponse(); };
class CMsgSOCacheSubscribed { public: virtual ~CMsgSOCacheSubscribed(); };
class CMsgSOCacheSubscribedUpToDate { public: virtual ~CMsgSOCacheSubscribedUpToDate(); };
class CMsgSOCacheUnsubscribed { public: virtual ~CMsgSOCacheUnsubscribed(); };
class CMsgSOMultipleObjects { public: virtual ~CMsgSOMultipleObjects(); };
class CMsgSOSingleObject { public: virtual ~CMsgSOSingleObject(); };
class CMsgGCStorePurchaseInit { public: virtual ~CMsgGCStorePurchaseInit(); };
class CMsgGCStorePurchaseInitResponse { public: virtual ~CMsgGCStorePurchaseInitResponse(); };
class CMsgGCStorePurchaseFinalize { public: virtual ~CMsgGCStorePurchaseFinalize(); };
class CMsgGCStorePurchaseFinalizeResponse { public: virtual ~CMsgGCStorePurchaseFinalizeResponse(); };
class CMsgGCStorePurchaseCancel { public: virtual ~CMsgGCStorePurchaseCancel(); };
class CMsgGCStorePurchaseCancelResponse { public: virtual ~CMsgGCStorePurchaseCancelResponse(); };
class CMsgClientToGCUnpackBundle { public: virtual ~CMsgClientToGCUnpackBundle(); };
class CMsgClientToGCUnpackBundleResponse { public: virtual ~CMsgClientToGCUnpackBundleResponse(); };
class CMsgGCToClientEventInfo { public: virtual ~CMsgGCToClientEventInfo(); };
class CMsgGCToClientDurationControlWarning { public: virtual ~CMsgGCToClientDurationControlWarning(); };
class CMsgGCToClientAcquireRegionModeInfo { public: virtual ~CMsgGCToClientAcquireRegionModeInfo(); };
class CMsgGCToClientDevMMStatus { public: virtual ~CMsgGCToClientDevMMStatus(); };
class CMsgGCToClientMatchmakingStopped { public: virtual ~CMsgGCToClientMatchmakingStopped(); };
class CMsgClientToGCPartyAction { public: virtual ~CMsgClientToGCPartyAction(); };
class CMsgGCToClientPartyEvent { public: virtual ~CMsgGCToClientPartyEvent(); };
class CMsgGCToClientUpdateConsoleCommands { public: virtual ~CMsgGCToClientUpdateConsoleCommands(); };
class CMsgGCClientVersionUpdated { public: virtual ~CMsgGCClientVersionUpdated(); };
class CMsgGCToClientCanRejoinParty { public: virtual ~CMsgGCToClientCanRejoinParty(); };
class CMsgGCToClientGameModifiersUpdated { public: virtual ~CMsgGCToClientGameModifiersUpdated(); };
class CMsgGCToClientCurrencyPricePoints { public: virtual ~CMsgGCToClientCurrencyPricePoints(); };
class CMsgGCToClientSDRTicket { public: virtual ~CMsgGCToClientSDRTicket(); };
class CMsgGCItemEditorReservationsRequest { public: virtual ~CMsgGCItemEditorReservationsRequest(); };
class CMsgGCItemEditorReservationsResponse { public: virtual ~CMsgGCItemEditorReservationsResponse(); };
class CMsgGCItemEditorReserveItemDef { public: virtual ~CMsgGCItemEditorReserveItemDef(); };
class CMsgGCItemEditorReserveItemDefResponse { public: virtual ~CMsgGCItemEditorReserveItemDefResponse(); };
class CMsgGCItemEditorReleaseReservation { public: virtual ~CMsgGCItemEditorReleaseReservation(); };
class CMsgGCItemEditorReleaseReservationResponse { public: virtual ~CMsgGCItemEditorReleaseReservationResponse(); };
class CMsgSortItems { public: virtual ~CMsgSortItems(); };
class CMsgGCSetItemPosition { public: virtual ~CMsgGCSetItemPosition(); };
class CMsgClientToGCLookupAccountNameResponse { public: virtual ~CMsgClientToGCLookupAccountNameResponse(); };
class CMsgClientToGCLookupAccountName { public: virtual ~CMsgClientToGCLookupAccountName(); };
class CMsgGCToClientPollFileRequest { public: virtual ~CMsgGCToClientPollFileRequest(); };
class CMsgGCToClientPollFileResponse { public: virtual ~CMsgGCToClientPollFileResponse(); };
class CMsgReplicateConVars { public: virtual ~CMsgReplicateConVars(); };
class CMsgConVarValue { public: virtual ~CMsgConVarValue(); };
class CMsgClientToGCUnlockCrate { public: virtual ~CMsgClientToGCUnlockCrate(); };

namespace GCSDK {
template class CProtoBufMsgMemoryPool<CMsgSOCacheSubscriptionRefresh>; // src: RTTI (server.dll:0x373070, client.dll:0xa8ba30)
template class CProtoBufMsgMemoryPool<CMsgGCToServerUpdateConsoleCommands>; // src: RTTI (server.dll:0x373110)
template class CProtoBufMsgMemoryPool<CMsgGCToServerAddSpectatorResponse>; // src: RTTI (server.dll:0x373b70)
template class CProtoBufMsgMemoryPool<CMsgGCToServerAddSpectator>; // src: RTTI (server.dll:0x373c10)
template class CProtoBufMsgMemoryPool<CMsgGCToServerCancelAllocateForMatch>; // src: RTTI (server.dll:0x373cb0)
template class CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatchResponse>; // src: RTTI (server.dll:0x373d50)
template class CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatch>; // src: RTTI (server.dll:0x373df0)
template class CProtoBufMsgMemoryPool<CMsgGCToServerRequestPing>; // src: RTTI (server.dll:0x373e90)
template class CProtoBufMsgMemoryPool<CMsgGCServerVersionUpdated>; // src: RTTI (server.dll:0x373f30)
template class CProtoBufMsgMemoryPool<CMsgClientWelcome_Server>; // src: RTTI (server.dll:0x373fd0)
template class CProtoBufMsgMemoryPool<CMsgUpdateItemSchema>; // src: RTTI (server.dll:0x9cabb0, client.dll:0x921aa0)
template class CProtoBufMsgMemoryPool<CGCMsgCompressedMsgToClient>; // src: RTTI (server.dll:0xb433c0, client.dll:0xa8b530)
template class CProtoBufMsgMemoryPool<CMsgClientHello>; // src: RTTI (server.dll:0xb43460, client.dll:0xa8b5d0)
template class CProtoBufMsgMemoryPool<CMsgClientWelcome>; // src: RTTI (server.dll:0xb43500, client.dll:0x661720)
template class CProtoBufMsgMemoryPool<CMsgConnectionStatus>; // src: RTTI (server.dll:0xb435a0, client.dll:0xa8b670)
template class CProtoBufMsgMemoryPool<CMsgGCClientPing>; // src: RTTI (server.dll:0xb43640, client.dll:0xa8b710)
template class CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarRequest>; // src: RTTI (server.dll:0xb436e0, client.dll:0xa8b7b0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarResponse>; // src: RTTI (server.dll:0xb43780, client.dll:0xa8b850)
template class CProtoBufMsgMemoryPool<CMsgSOCacheSubscribed>; // src: RTTI (server.dll:0xb43820, client.dll:0xa8b8f0)
template class CProtoBufMsgMemoryPool<CMsgSOCacheSubscribedUpToDate>; // src: RTTI (server.dll:0xb438c0, client.dll:0xa8b990)
template class CProtoBufMsgMemoryPool<CMsgSOCacheUnsubscribed>; // src: RTTI (server.dll:0xb43960, client.dll:0xa8bad0)
template class CProtoBufMsgMemoryPool<CMsgSOMultipleObjects>; // src: RTTI (server.dll:0xb43a00, client.dll:0xa8bb70)
template class CProtoBufMsgMemoryPool<CMsgSOSingleObject>; // src: RTTI (server.dll:0xb43aa0, client.dll:0xa8bc10)
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseInit>; // src: RTTI (client.dll:0x122310)
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseInitResponse>; // src: RTTI (client.dll:0x1223b0)
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseFinalize>; // src: RTTI (client.dll:0x122450)
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseFinalizeResponse>; // src: RTTI (client.dll:0x1224f0)
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseCancel>; // src: RTTI (client.dll:0x122590)
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseCancelResponse>; // src: RTTI (client.dll:0x122630)
template class CProtoBufMsgMemoryPool<CMsgClientToGCUnpackBundle>; // src: RTTI (client.dll:0x1226d0)
template class CProtoBufMsgMemoryPool<CMsgClientToGCUnpackBundleResponse>; // src: RTTI (client.dll:0x122770)
template class CProtoBufMsgMemoryPool<CMsgGCToClientEventInfo>; // src: RTTI (client.dll:0x122e30)
template class CProtoBufMsgMemoryPool<CMsgGCToClientDurationControlWarning>; // src: RTTI (client.dll:0x122ed0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientAcquireRegionModeInfo>; // src: RTTI (client.dll:0x122f70)
template class CProtoBufMsgMemoryPool<CMsgGCToClientDevMMStatus>; // src: RTTI (client.dll:0x123010)
template class CProtoBufMsgMemoryPool<CMsgGCToClientMatchmakingStopped>; // src: RTTI (client.dll:0x1230b0)
template class CProtoBufMsgMemoryPool<CMsgClientToGCPartyAction>; // src: RTTI (client.dll:0x1b5cd0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientPartyEvent>; // src: RTTI (client.dll:0x1b5ec0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientUpdateConsoleCommands>; // src: RTTI (client.dll:0x661680)
template class CProtoBufMsgMemoryPool<CMsgGCClientVersionUpdated>; // src: RTTI (client.dll:0x6617c0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientCanRejoinParty>; // src: RTTI (client.dll:0x661dc0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientGameModifiersUpdated>; // src: RTTI (client.dll:0x661e60)
template class CProtoBufMsgMemoryPool<CMsgGCToClientCurrencyPricePoints>; // src: RTTI (client.dll:0x661f00)
template class CProtoBufMsgMemoryPool<CMsgGCToClientSDRTicket>; // src: RTTI (client.dll:0x661fa0)
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReservationsRequest>; // src: RTTI (client.dll:0x6d5080)
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReservationsResponse>; // src: RTTI (client.dll:0x6d5120)
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReserveItemDef>; // src: RTTI (client.dll:0x6d51c0)
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReserveItemDefResponse>; // src: RTTI (client.dll:0x6d5260)
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReleaseReservation>; // src: RTTI (client.dll:0x6d5300)
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReleaseReservationResponse>; // src: RTTI (client.dll:0x6d53a0)
template class CProtoBufMsgMemoryPool<CMsgSortItems>; // src: RTTI (client.dll:0x921820)
template class CProtoBufMsgMemoryPool<CMsgGCSetItemPosition>; // src: RTTI (client.dll:0x9218c0)
template class CProtoBufMsgMemoryPool<CMsgClientToGCLookupAccountNameResponse>; // src: RTTI (client.dll:0x921960)
template class CProtoBufMsgMemoryPool<CMsgClientToGCLookupAccountName>; // src: RTTI (client.dll:0x921a00)
template class CProtoBufMsgMemoryPool<CMsgGCToClientPollFileRequest>; // src: RTTI (client.dll:0x9389c0)
template class CProtoBufMsgMemoryPool<CMsgGCToClientPollFileResponse>; // src: RTTI (client.dll:0x938a60)
template class CProtoBufMsgMemoryPool<CMsgReplicateConVars>; // src: RTTI (client.dll:0x938b00)
template class CProtoBufMsgMemoryPool<CMsgConVarValue>; // src: RTTI (client.dll:0x938ba0)
template class CProtoBufMsgMemoryPool<CMsgClientToGCUnlockCrate>; // src: RTTI (client.dll:0x93a2c0)
} // namespace GCSDK
