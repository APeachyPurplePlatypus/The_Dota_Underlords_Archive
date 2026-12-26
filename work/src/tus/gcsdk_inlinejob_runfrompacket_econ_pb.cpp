// src: RTTI (2 client.dll GCSDK::CGCClientProtoJob<T>::BRunFromPacket instances from econ_gcmessages.proto:
//            0x65ff00 CMsgGCToClientCurrencyPricePoints, 0x91f400 CMsgClientToGCLookupAccountNameResponse = 12 .pdata rows / 1,208 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj econ_gcmessages).

#include "include/gcsdk_inlinejob_runfrompacket_game.h"
#include "econ_gcmessages.pb.h"

namespace GCSDK {

template bool CGCClientProtoJob<CMsgGCToClientCurrencyPricePoints>::BRunFromPacket(IMsgNetPacket* pPacket);
template bool CGCClientProtoJob<CMsgClientToGCLookupAccountNameResponse>::BRunFromPacket(IMsgNetPacket* pPacket);

} // namespace GCSDK
