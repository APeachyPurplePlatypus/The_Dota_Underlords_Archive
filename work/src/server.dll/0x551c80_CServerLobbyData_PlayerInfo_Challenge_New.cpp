// src: RTTI - server.dll vftable 0xe96f48, slot 2, CServerLobbyData_PlayerInfo_Challenge.
// src: schema - dac_gcmessages_common.proto, CServerLobbyData_PlayerInfo.Challenge.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCServerLobbyData_PlayerInfo_Challenge()
{
    // The callback at 0x54ee70 constructs the default instance at 0x12649d0.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCServerLobbyData_PlayerInfo_ChallengeImpl);
}
}

CServerLobbyData_PlayerInfo_Challenge::CServerLobbyData_PlayerInfo_Challenge()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCServerLobbyData_PlayerInfo_Challenge();

    _cached_size_ = 0;
    // All six contiguous uint32 fields have the protobuf default of zero.
    std::memset(&challenge_id_, 0, 6 * sizeof(challenge_id_));
}

CServerLobbyData_PlayerInfo_Challenge*
CServerLobbyData_PlayerInfo_Challenge::New(google::protobuf::Arena* arena) const
{
    auto* challenge = new CServerLobbyData_PlayerInfo_Challenge;
    if (arena)
        arena->Own(challenge);
    return challenge;
}
