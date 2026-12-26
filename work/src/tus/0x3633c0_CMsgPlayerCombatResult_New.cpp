// src: RTTI CMsgPlayerCombatResult, client.dll vtable 0xdb30b0 slot 3.
// src: dac_gamemessages.proto, protoc 3.5.1. The once callback at 0x368d30
// constructs the default instance at 0x1134b10 excluded by the constructor.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgPlayerCombatResult() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlayerCombatResultImpl);
}
}

CMsgPlayerCombatResult::CMsgPlayerCombatResult() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPlayerCombatResult();

    _cached_size_ = 0;
    const auto scalarBytes = reinterpret_cast<char*>(&gold_from_victory_) -
                             reinterpret_cast<char*>(&player_slot_) + sizeof(gold_from_victory_);
    std::memset(&player_slot_, 0, scalarBytes);
    clear_has_opponent();
}

CMsgPlayerCombatResult* CMsgPlayerCombatResult::New(google::protobuf::Arena* arena) const {
    auto* result = new CMsgPlayerCombatResult;
    if (arena)
        arena->Own(result);
    return result;
}
