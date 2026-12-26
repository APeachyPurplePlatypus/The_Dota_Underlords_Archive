// src: RTTI .?AV?$CProtoBufMsgMemoryPool@V<message>@@@GCSDK@@ (server.dll): the vtable that holds the function in slot 1 names the message.
// Recipe: game area, 14.29.30148 valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast, linked with the message objects
//         base_gcmessages, dac_gcmessages_server, gcsdk_gcmessages.
#include "base_gcmessages.pb.h"
#include "dac_gcmessages_server.pb.h"
#include "gcsdk_gcmessages.pb.h"
#include "source2/gcsdk_mempool_getname.h"

// src: RTTI .?AV?$CProtoBufMsgMemoryPool@VCMsgClientWelcome_Server@@@GCSDK@@ (server.dll); the subclass has no message of its own,
//      as in gcsdk_inlinejob_runfrompacket_gcsdk_pb.cpp.
class CMsgClientWelcome_Server : public CMsgClientWelcome {};

namespace GCSDK {

template CUtlString CProtoBufMsgMemoryPool<CMsgSOCacheSubscriptionRefresh>::GetName(); // server.dll:0x372e40
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerUpdateConsoleCommands>::GetName(); // server.dll:0x372f80
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerAddSpectatorResponse>::GetName(); // server.dll:0x373210
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerAddSpectator>::GetName(); // server.dll:0x373340
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerCancelAllocateForMatch>::GetName(); // server.dll:0x373470
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatchResponse>::GetName(); // server.dll:0x3735a0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatch>::GetName(); // server.dll:0x3736d0
template CUtlString CProtoBufMsgMemoryPool<CMsgGCToServerRequestPing>::GetName(); // server.dll:0x373800
template CUtlString CProtoBufMsgMemoryPool<CMsgGCServerVersionUpdated>::GetName(); // server.dll:0x373930
template CUtlString CProtoBufMsgMemoryPool<CMsgUpdateItemSchema>::GetName(); // server.dll:0x9caae0
template CUtlString CProtoBufMsgMemoryPool<CMsgClientWelcome_Server>::GetName(); // server.dll:0x373aa0

} // namespace GCSDK
