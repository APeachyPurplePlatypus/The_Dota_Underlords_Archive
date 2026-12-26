// src: RTTI - client.dll vftable 0xdb6dd0, slot 3.
// src: schema - dac_gamemessages.proto, CMsgPublicPostMatchStats.
// Callback 0x369bf0 constructs the default instance at 0x1135110.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgPublicPostMatchStats() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPublicPostMatchStatsImpl);
}
}

CMsgPublicPostMatchStats::CMsgPublicPostMatchStats()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPublicPostMatchStats();
    _cached_size_ = 0;
    ::memset(&match_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&match_id_)) + sizeof(game_mode_));
}

CMsgPublicPostMatchStats*
CMsgPublicPostMatchStats::New(google::protobuf::Arena* arena) const {
    auto* stats = new CMsgPublicPostMatchStats;
    if (arena)
        arena->Own(stats);
    return stats;
}
