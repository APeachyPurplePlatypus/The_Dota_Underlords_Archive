// src: RTTI - client.dll CMsgGameModeState vftable 0xdc0508, slot 3.
// src: schema - dac_gamemessages.proto, CMsgGameModeState.details.
// The once callback at 0x36b320 constructs the default instance at 0x1135960.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgGameModeState() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgGameModeStateImpl);
}
}

CMsgGameModeState::CMsgGameModeState() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgGameModeState();
    _cached_size_ = 0;
    clear_has_details();
}

CMsgGameModeState* CMsgGameModeState::New(google::protobuf::Arena* arena) const {
    auto* state = new CMsgGameModeState;
    if (arena)
        arena->Own(state);
    return state;
}
