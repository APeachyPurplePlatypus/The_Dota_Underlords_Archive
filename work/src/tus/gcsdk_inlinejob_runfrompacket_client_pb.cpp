// src: RTTI (10 client.dll GCSDK::CGCClientProtoJob<T>::BRunFromPacket instances from dac_gcmessages_client.proto:
//            0x11e9c0 CMsgGCToClientEventInfo, 0x11f6e0 CMsgGCToClientDurationControlWarning,
//            0x11f940 CMsgGCToClientAcquireRegionModeInfo, 0x11fba0 CMsgGCToClientDevMMStatus,
//            0x11fe00 CMsgGCToClientMatchmakingStopped, 0x1b5490 CMsgGCToClientPartyEvent,
//            0x65fa40 CMsgGCToClientCanRejoinParty, 0x65fca0 CMsgGCToClientGameModifiersUpdated,
//            0x660620 CMsgGCToClientUpdateConsoleCommands, 0x660880 CMsgGCToClientSDRTicket = 60 .pdata rows / 6,040 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj dac_gcmessages_client).

#include "include/gcsdk_inlinejob_runfrompacket_game.h"
#include "dac_gcmessages_client.pb.h"

namespace GCSDK {

template bool CGCClientProtoJob<CMsgGCToClientEventInfo>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientDurationControlWarning>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientAcquireRegionModeInfo>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientDevMMStatus>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientMatchmakingStopped>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientPartyEvent>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientCanRejoinParty>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientGameModifiersUpdated>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientUpdateConsoleCommands>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgGCToClientSDRTicket>::BRunFromPacket(IMsgNetPacket* pPacket);

} // namespace GCSDK
