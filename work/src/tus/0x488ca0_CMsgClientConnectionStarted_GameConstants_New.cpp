// src: RTTI CMsgClientConnectionStarted_GameConstants, server.dll vtable 0xe84f48 slot 3.
// src: dac_gamemessages.proto, protoc 3.5.1. The once callback at 0x48f1e0
// constructs the default instance at 0x1261d60 and sets game_mode_settings_.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgClientConnectionStarted_GameConstants() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientConnectionStarted_GameConstantsImpl);
}
}

CMsgClientConnectionStarted_GameConstants::CMsgClientConnectionStarted_GameConstants()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientConnectionStarted_GameConstants();

    _cached_size_ = 0;
    const auto fieldBytes = reinterpret_cast<char*>(&prestige_level_) -
                            reinterpret_cast<char*>(&game_mode_settings_) + sizeof(prestige_level_);
    std::memset(&game_mode_settings_, 0, fieldBytes);
}

CMsgClientConnectionStarted_GameConstants* CMsgClientConnectionStarted_GameConstants::New(
    google::protobuf::Arena* arena) const {
    auto* result = new CMsgClientConnectionStarted_GameConstants;
    if (arena)
        arena->Own(result);
    return result;
}
