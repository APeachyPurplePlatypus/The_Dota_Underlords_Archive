// src: RTTI - CSODACLobby, server.dll vftable 0xe9a2c0 slot 3 (New without arena).
// src: schema - dac_gcmessages_common.proto. Callback 0x54f290 constructs
// the default lobby at 0x1264da0, which must skip recursive initialization.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCSODACLobby() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSODACLobbyImpl);
}
}

CSODACLobby::CSODACLobby() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCSODACLobby();

    _cached_size_ = 0;
    constexpr auto fieldBytes = offsetof(CSODACLobby, game_mode_) + sizeof(game_mode_)
                              - offsetof(CSODACLobby, server_version_);
    std::memset(&server_version_, 0, fieldBytes);
}

CSODACLobby* CSODACLobby::New(google::protobuf::Arena* arena) const {
    auto* lobby = new CSODACLobby;
    if (arena)
        arena->Own(lobby);
    return lobby;
}
