// src: RTTI .?AV?$CProtoBufMsgMemoryPool@V<message>@@@GCSDK@@ (client.dll): the vtable that holds the function in slot 1 names the message.
// Recipe: game area, 14.29.30148 valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast, linked with the message objects
//         base_gcmessages, dac_gcmessages_client, econ_gcmessages, gcsdk_gcmessages.
#include "base_gcmessages.pb.h"
#include "dac_gcmessages_client.pb.h"
#include "econ_gcmessages.pb.h"
#include "gcsdk_gcmessages.pb.h"
#include "source2/gcsdk_mempool_getname.h"

namespace GCSDK {

template CUtlString CProtoBufMsgMemoryPool<CMsgGCStorePurchaseInit>::GetName(); // client.dll:0x1219d0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCStorePurchaseInitResponse>::GetName(); // client.dll:0x121b00
template CUtlString CProtoBufMsgMemoryPool<CMsgGCStorePurchaseFinalize>::GetName(); // client.dll:0x121c30
template CUtlString CProtoBufMsgMemoryPool<CMsgGCStorePurchaseFinalizeResponse>::GetName(); // client.dll:0x121d70
template CUtlString CProtoBufMsgMemoryPool<CMsgGCStorePurchaseCancel>::GetName(); // client.dll:0x121ea0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCStorePurchaseCancelResponse>::GetName(); // client.dll:0x121fd0
template CUtlString CProtoBufMsgMemoryPool<CMsgClientToGCUnpackBundle>::GetName(); // client.dll:0x122100
template CUtlString CProtoBufMsgMemoryPool<CMsgClientToGCUnpackBundleResponse>::GetName(); // client.dll:0x122240
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientEventInfo>::GetName(); // client.dll:0x122840
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientDurationControlWarning>::GetName(); // client.dll:0x122970
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientAcquireRegionModeInfo>::GetName(); // client.dll:0x122ab0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientDevMMStatus>::GetName(); // client.dll:0x122c30
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientMatchmakingStopped>::GetName(); // client.dll:0x122d60
template CUtlString CProtoBufMsgMemoryPool<CMsgClientToGCPartyAction>::GetName(); // client.dll:0x1b5c00
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientPartyEvent>::GetName(); // client.dll:0x1b5df0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientUpdateConsoleCommands>::GetName(); // client.dll:0x661310
template CUtlString CProtoBufMsgMemoryPool<CMsgClientWelcome>::GetName(); // client.dll:0x661480
template CUtlString CProtoBufMsgMemoryPool<CMsgGCClientVersionUpdated>::GetName(); // client.dll:0x6615b0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientCanRejoinParty>::GetName(); // client.dll:0x6618c0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientGameModifiersUpdated>::GetName(); // client.dll:0x661a30
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientCurrencyPricePoints>::GetName(); // client.dll:0x661bb0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientSDRTicket>::GetName(); // client.dll:0x661cf0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCItemEditorReservationsRequest>::GetName(); // client.dll:0x6d4960
template CUtlString CProtoBufMsgMemoryPool<CMsgGCItemEditorReservationsResponse>::GetName(); // client.dll:0x6d4aa0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCItemEditorReserveItemDef>::GetName(); // client.dll:0x6d4be0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCItemEditorReserveItemDefResponse>::GetName(); // client.dll:0x6d4d20
template CUtlString CProtoBufMsgMemoryPool<CMsgGCItemEditorReleaseReservation>::GetName(); // client.dll:0x6d4e60
template CUtlString CProtoBufMsgMemoryPool<CMsgGCItemEditorReleaseReservationResponse>::GetName(); // client.dll:0x6d4f90
template CUtlString CProtoBufMsgMemoryPool<CMsgSortItems>::GetName(); // client.dll:0x921020
template CUtlString CProtoBufMsgMemoryPool<CMsgGCSetItemPosition>::GetName(); // client.dll:0x921150
template CUtlString CProtoBufMsgMemoryPool<CMsgClientToGCLookupAccountNameResponse>::GetName(); // client.dll:0x921290
template CUtlString CProtoBufMsgMemoryPool<CMsgClientToGCLookupAccountName>::GetName(); // client.dll:0x9213c0
template CUtlString CProtoBufMsgMemoryPool<CMsgUpdateItemSchema>::GetName(); // client.dll:0x921500
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientPollFileRequest>::GetName(); // client.dll:0x938500
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToClientPollFileResponse>::GetName(); // client.dll:0x938630
template CUtlString CProtoBufMsgMemoryPool<CMsgReplicateConVars>::GetName(); // client.dll:0x938770
template CUtlString CProtoBufMsgMemoryPool<CMsgConVarValue>::GetName(); // client.dll:0x9388f0
template CUtlString CProtoBufMsgMemoryPool<CMsgClientToGCUnlockCrate>::GetName(); // client.dll:0x93a1f0

} // namespace GCSDK
