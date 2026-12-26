// src: schema - dac_gamemessages.proto map<uint32, CMsgRoundCombatGlobal.EventList>.
// server.dll 0x488990 calls the four-argument Arena::Create at 0x4f1810.
// Keep the allocation of the inner map at that library boundary.
#include "pb_tier0_new.h"
namespace protobuf_dac_5fgamemessages_2eproto {
// noinline: server.dll 0x488a3d calls the 78-byte once wrapper at 0x48ef30.
__declspec(noinline) void InitDefaultsCMsgRoundCombatGlobal();
}

#include "../../protos/mapfix/dac_gamemessages.pb.h"

namespace google {
namespace protobuf {
using CombatEventsMap = Map<uint32, CMsgRoundCombatGlobal_EventList>;

extern template
CombatEventsMap::InnerMap* Arena::Create<CombatEventsMap::InnerMap>(
    Arena*, uint32&&, CombatEventsMap::hasher&&, CombatEventsMap::Allocator&&);
}  // namespace protobuf
}  // namespace google

#include "../../protos/mapfix/dac_gamemessages.pb.cc"
