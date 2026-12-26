#pragma once
// The player whose board is on the screen.
// src: the same code is expanded in client.dll:0x61e7f0 (the prop command) and 0x160820 (the board spray message).
// The includer adds the generated dac_gamemessages.pb.h to its include path (/I work/protos/gen).
#include "source2/client_entities.h"
#include "source2/client_dac_combat_clock.h"
#include "source2/dac_client_player_lookup.h"

extern PlayerSlot_t g_ViewedPlayerSlot; // src: client.dll:0x115a7d8

const uint32_t k_nCombatTypeAway = 3; // guess: name; the fight is played at the opponent's board

// guess: names
inline ERoundState GetRoundState() {
    const CMsgMatchState* pMatchState = g_DACClientSimulation.m_pMatchState;
    if (!pMatchState)
        return ERoundState_Preparing;
    return pMatchState->round_state();
}

inline bool IsCombatPlaying() {
    return g_pDACCombatClock && !g_pDACCombatClock->m_bFinished;
}

inline bool IsAwayCombat(const CMsgPublicPlayerState* pPlayerState) {
    return pPlayerState && pPlayerState->combat_type() == k_nCombatTypeAway;
}

// The player whose board is on the screen.
inline PlayerSlot_t GetViewedBoardSlot() {
    PlayerSlot_t slot = g_ViewedPlayerSlot;
    const CMsgPublicPlayerState* pPlayerState = FindPublicPlayerState(slot);
    ERoundState eRoundState = GetRoundState();
    bool bCombatPlaying = IsCombatPlaying();
    bool bAway = IsAwayCombat(pPlayerState);
    if (eRoundState == ERoundState_Combat && bCombatPlaying && bAway)
        slot.m_nSlot = static_cast<uint8_t>(pPlayerState->opponent_player_slot());
    return slot;
}
