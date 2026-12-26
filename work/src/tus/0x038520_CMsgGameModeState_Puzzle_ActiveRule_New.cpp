// src: RTTI - host.dll vftable 0x2fc770, slot 3.
// src: schema - dac_gamemessages.proto, CMsgGameModeState_Puzzle.ActiveRule.
// The once callback at 0x03f0f0 constructs the default instance at 0x3ac338.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgGameModeState_Puzzle_ActiveRule() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgGameModeState_Puzzle_ActiveRuleImpl);
}
}

CMsgGameModeState_Puzzle_ActiveRule::CMsgGameModeState_Puzzle_ActiveRule()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgGameModeState_Puzzle_ActiveRule();
    _cached_size_ = 0;
    // protoc clears the contiguous scalar fields together, including alignment bytes.
    const auto* end = reinterpret_cast<const char*>(&current_value_) + sizeof(current_value_);
    std::memset(&rule_, 0, end - reinterpret_cast<const char*>(&rule_));
}

CMsgGameModeState_Puzzle_ActiveRule*
CMsgGameModeState_Puzzle_ActiveRule::New(google::protobuf::Arena* arena) const {
    auto* activeRule = new CMsgGameModeState_Puzzle_ActiveRule;
    if (arena)
        arena->Own(activeRule);
    return activeRule;
}
