// src: RTTI (2 GCSDK::CGCClientProtoJob<T>::BRunFromPacket instances from gcsdk_gcmessages.proto:
//            client.dll:0x6603c0 CMsgClientWelcome, server.dll:0x36dee0 CMsgClientWelcome_Server = 12 .pdata rows / 1,208 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj gcsdk_gcmessages).

#include "include/gcsdk_inlinejob_runfrompacket_game.h"
#include "gcsdk_gcmessages.pb.h"

// src: RTTI .?AV?$CProtoBufMsg@VCMsgClientWelcome_Server@@@GCSDK@@ (server.dll:0xdde4c8)
// Server wrapper subclass over CMsgClientWelcome so its static message pool is distinct from client.
class CMsgClientWelcome_Server : public CMsgClientWelcome {};

namespace GCSDK {

template bool CGCClientProtoJob<CMsgClientWelcome>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgClientWelcome_Server>::BRunFromPacket(IMsgNetPacket* pPacket);

} // namespace GCSDK
