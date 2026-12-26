// src: RTTI CDACClientSimulation
// src: guess - find the local human by account and check their health.
#include "source2/dac_client_player_states.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

bool CDACClientSimulation::IsLocalPlayerAlive() const
{
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int index = m_mapPublicPlayerStates.Find(slot);
    if (index == m_mapPublicPlayerStates.InvalidIndex())
        return false;
    const auto* state = m_mapPublicPlayerStates.Element(index);
    if (!state)
        return false;
    return state->health() > 0;
}
