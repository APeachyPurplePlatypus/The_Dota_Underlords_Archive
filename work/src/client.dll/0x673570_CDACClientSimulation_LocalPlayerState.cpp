// src: guess - members of CDACClientSimulation that read the public state of the local player (this = client.dll:0x1159bd0 at every
//      caller; the caller 0x153201 gives the second result to the panel class "CanFastForward").
#include "source2/dac_client_player_states.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

// client.dll:0x673570
bool CDACClientSimulation::IsLocalPlayerUnit(int nEntIndex) const
{
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int index = m_mapPublicPlayerStates.Find(slot);
    if (index == m_mapPublicPlayerStates.InvalidIndex())
        return false;
    const auto* state = m_mapPublicPlayerStates.Element(index);
    if (!state)
        return false;
    for (const CMsgUnit& unit : state->units()) {
        if (unit.entindex() == nEntIndex)
            return true;
    }
    return false;
}

// guess: name
static inline bool IsPracticeGameMode(int nGameMode)
{
    switch (nGameMode) {
    case k_EDACGameMode_Sandbox:
        return true;
    case k_EDACGameMode_Puzzle:
        return true;
    default:
        return false;
    }
}

// client.dll:0x6774f0
bool CDACClientSimulation::CanFastForward() const
{
    if (m_bInDeveloperMode || !m_bIsSingleHumanGame)
        return false;
    if (!m_pMatchState || m_pMatchState->game_state() != EGameState_Playing)
        return false;
    switch (m_pMatchState->round_state()) {
    case ERoundState_Preparing:
        break;
    case ERoundState_Combat:
        if (!IsPracticeGameMode(m_nGameMode))
            return false;
        break;
    default:
        return false;
    }
    return IsLocalPlayerAlive() && m_nUnkd40 > 2;
}

// client.dll:0x6736b0, recorded from 0x6736b0_CDACClientSimulation_IsLocalPlayerAlive.cpp; expanded in the function above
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
