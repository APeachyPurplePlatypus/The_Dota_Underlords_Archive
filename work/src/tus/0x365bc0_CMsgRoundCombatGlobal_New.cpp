// src: schema - dac_gamemessages.proto map<uint32, CMsgRoundCombatGlobal.EventList>.
// client.dll 0x365bc0 calls the four-argument Arena::Create at 0x3d11a0.
// Keep the allocation of the inner map at that library boundary.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"

namespace google {
namespace protobuf {
using CombatEventsMap = Map<uint32, CMsgRoundCombatGlobal_EventList>;

extern template
CombatEventsMap::InnerMap* Arena::Create<CombatEventsMap::InnerMap>(
    Arena*, uint32&&, CombatEventsMap::hasher&&, CombatEventsMap::Allocator&&);
}  // namespace protobuf
}  // namespace google

#include <google/protobuf/stubs/once.h>

// src: schema - client inlines the once check and constructs a FunctionClosure0.
namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgRoundCombatGlobal() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgRoundCombatGlobalImpl);
}
}

CMsgRoundCombatGlobal::CMsgRoundCombatGlobal()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgRoundCombatGlobal();
    _cached_size_ = 0;
    round_number_ = 0;
}

CMsgRoundCombatGlobal* CMsgRoundCombatGlobal::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgRoundCombatGlobal;
    if (arena)
        arena->Own(message);
    return message;
}
