// src: RTTI (5 server.dll GCSDK::CGCClientProtoJob<T>::BRunFromPacket instances from dac_gcmessages_server.proto:
//            0x36cda0 CMsgGCToServerAddSpectator, 0x36d000 CMsgGCToServerCancelAllocateForMatch,
//            0x36d550 CMsgGCToServerAllocateForMatch, 0x36d7c0 CMsgGCToServerUpdateConsoleCommands,
//            0x36da20 CMsgGCToServerRequestPing = 30 .pdata rows / 3,020 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj dac_gcmessages_server).

#include "include/gcsdk_inlinejob_runfrompacket_game.h"
#include "dac_gcmessages_server.pb.h"

namespace GCSDK {

template bool CGCClientProtoJob<CMsgGCToServerAddSpectator>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToServerCancelAllocateForMatch>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToServerAllocateForMatch>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToServerUpdateConsoleCommands>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToServerRequestPing>::BRunFromPacket(IMsgNetPacket* pPacket);

} // namespace GCSDK
