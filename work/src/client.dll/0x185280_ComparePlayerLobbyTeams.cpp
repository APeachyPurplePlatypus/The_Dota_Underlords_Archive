// src: guess - compare public player states by lobby team, favoring the local team.
// src: dac_gamemessages.proto CMsgPublicPlayerState.lobby_team at +0x13c.
#include "source2/dac_client_player_states.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

bool ComparePlayerLobbyTeams(const CMsgPublicPlayerState& left, const CMsgPublicPlayerState& right)
{
    const auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
    const int index = states.Find(g_DACClientSimulation.GetLocalPlayerSlot());
    const auto* local = index != states.InvalidIndex() ? states.Element(index) : nullptr;
    if (local) {
        if (left.lobby_team() == local->lobby_team())
            return true;
        if (right.lobby_team() == local->lobby_team())
            return false;
    }
    return left.lobby_team() < right.lobby_team();
}
