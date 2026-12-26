// src: RTTI - server.dll vftable 0xe96a98, slot 3.
// src: schema - dac_gcmessages_common.proto, CServerLobbyData.PlayerInfo.
// Callback 0x54f110 constructs the default instance at 0x12646f0.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCServerLobbyData_PlayerInfo() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCServerLobbyData_PlayerInfoImpl);
}
}

CServerLobbyData_PlayerInfo::CServerLobbyData_PlayerInfo()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCServerLobbyData_PlayerInfo();
    _cached_size_ = 0;
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&global_leaderboard_rank_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(global_leaderboard_rank_));
}

CServerLobbyData_PlayerInfo*
CServerLobbyData_PlayerInfo::New(google::protobuf::Arena* arena) const {
    auto* player = new CServerLobbyData_PlayerInfo;
    if (arena)
        arena->Own(player);
    return player;
}
