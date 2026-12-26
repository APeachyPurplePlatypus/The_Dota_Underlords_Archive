// src: RTTI - server.dll vftable 0xe75320, slot 2, CMsgMatchState_TeamInfo.
// src: schema - dac_gamemessages.proto, CMsgMatchState.TeamInfo.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgMatchState_TeamInfo()
{
    // Callback 0x48be10 constructs the default TeamInfo at 0x1261340.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgMatchState_TeamInfoImpl);
}
}

CMsgMatchState_TeamInfo::CMsgMatchState_TeamInfo()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgMatchState_TeamInfo();

    _cached_size_ = 0;
    team_name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    // The schema places all three scalar fields consecutively.
    const size_t scalarBytes = sizeof(lobby_team_) + sizeof(team_mmr_level_)
                             + sizeof(team_leaderboard_place_);
    std::memset(&lobby_team_, 0, scalarBytes);
}

CMsgMatchState_TeamInfo* CMsgMatchState_TeamInfo::New(google::protobuf::Arena* arena) const
{
    auto* team = new CMsgMatchState_TeamInfo;
    if (arena)
        arena->Own(team);
    return team;
}
