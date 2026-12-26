// src: RTTI CMsgPublicPlayerState, host.dll vtable 0x300878 slot 3.
// src: schema dac_gamemessages.proto, protoc 3.5.1. The once wrapper at
// 0x03d940 invokes 0x03d6c0, which installs this vtable at 0x3acab0.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <cstring>

CMsgPublicPlayerState::CMsgPublicPlayerState() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPublicPlayerState();

    const auto* empty = &google::protobuf::internal::GetEmptyStringAlreadyInited();
    bot_persona_name_.UnsafeSetDefault(empty);
    persona_name_.UnsafeSetDefault(empty);
    const auto scalarBytes = reinterpret_cast<char*>(&stat_best_victory_units_) -
                             reinterpret_cast<char*>(&board_buddy_) + sizeof(stat_best_victory_units_);
    std::memset(&board_buddy_, 0, scalarBytes);
    clear_has_opponent();
    _cached_size_ = 0;
}

CMsgPublicPlayerState* CMsgPublicPlayerState::New(google::protobuf::Arena* arena) const {
    auto* result = new CMsgPublicPlayerState;
    if (arena)
        arena->Own(result);
    return result;
}
