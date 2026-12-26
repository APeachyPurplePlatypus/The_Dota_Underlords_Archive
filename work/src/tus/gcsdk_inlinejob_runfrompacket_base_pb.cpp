// src: RTTI (3 GCSDK::CGCClientProtoJob<T>::BRunFromPacket instances from base_gcmessages.proto:
//            server.dll:0x36dc80 CMsgGCServerVersionUpdated, client.dll:0x660160 CMsgGCClientVersionUpdated,
//            client.dll:0x938000 CMsgGCToClientPollFileRequest = 18 .pdata rows / 1,812 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj base_gcmessages).

#include "include/gcsdk_inlinejob_runfrompacket_game.h"
#include "base_gcmessages.pb.h"

namespace GCSDK {

template bool CGCClientProtoJob<CMsgGCServerVersionUpdated>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCClientVersionUpdated>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientPollFileRequest>::BRunFromPacket(IMsgNetPacket* pPacket);

} // namespace GCSDK
