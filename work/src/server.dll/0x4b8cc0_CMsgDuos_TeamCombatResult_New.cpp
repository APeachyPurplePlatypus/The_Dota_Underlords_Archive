// src: RTTI - CMsgDuos_TeamCombatResult, server.dll vftable 0xe829d8 slot 2.
// src: schema - dac_gamemessages.proto, six scalar fields after the cached size.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgamemessages_2eproto {
// The callback at 0x48c160 initializes the default instance at 0x1260d50.
void InitDefaultsCMsgDuos_TeamCombatResult()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgDuos_TeamCombatResultImpl);
}
}

CMsgDuos_TeamCombatResult::CMsgDuos_TeamCombatResult()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgDuos_TeamCombatResult();

    _cached_size_ = 0;
    std::memset(&player_slot_, 0, sizeof(player_slot_) + sizeof(opponent_slot_) +
        sizeof(damage_result_) + sizeof(teammate_slot_) + sizeof(teammate_opponent_slot_) +
        sizeof(teammate_damage_result_));
}

CMsgDuos_TeamCombatResult* CMsgDuos_TeamCombatResult::New(google::protobuf::Arena* arena) const
{
    auto* result = new CMsgDuos_TeamCombatResult;
    if (arena)
        arena->Own(result);
    return result;
}
