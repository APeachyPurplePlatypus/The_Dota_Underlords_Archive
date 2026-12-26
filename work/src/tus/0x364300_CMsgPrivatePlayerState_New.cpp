// src: RTTI CMsgPrivatePlayerState, client.dll vtable 0xdb66c8 slot 3.
// src: dac_gamemessages.proto, protoc 3.5.1. The once callback at 0x36a600
// constructs the default instance at 0x1134f50 excluded by the constructor.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgPrivatePlayerState() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPrivatePlayerStateImpl);
}
}

CMsgPrivatePlayerState::CMsgPrivatePlayerState() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPrivatePlayerState();

    _cached_size_ = 0;
    const auto fieldBytes = reinterpret_cast<char*>(&used_item_reward_reroll_this_round_) -
                            reinterpret_cast<char*>(&oldest_unclaimed_reward_) +
                            sizeof(used_item_reward_reroll_this_round_);
    std::memset(&oldest_unclaimed_reward_, 0, fieldBytes);
}

CMsgPrivatePlayerState* CMsgPrivatePlayerState::New(google::protobuf::Arena* arena) const {
    auto* result = new CMsgPrivatePlayerState;
    if (arena)
        arena->Own(result);
    return result;
}
