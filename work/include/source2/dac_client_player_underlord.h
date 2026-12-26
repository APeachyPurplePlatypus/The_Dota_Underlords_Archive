#pragma once
// The underlord a player has chosen, from the public player states.
// src: guess - an inline function of the client, expanded in client.dll:0x1545c0, 0x09d380 (its result is not used there) and 0x09d560.
#include "source2/dac_client_player_states.h"
#include "source2/dac_shareddefs.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

// guess: name. The underlord of a player, 0 without one.
inline UnderlordID_t GetPlayerUnderlord(PlayerSlot_t playerSlot) {
    if (playerSlot.m_nSlot == 0)
        return UnderlordID_t();
    PlayerSlot_t slot = playerSlot;
    int i = g_mapDACPublicPlayerStates.Find(slot);
    const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
    if (!pPlayerState)
        return UnderlordID_t();
    UnderlordID_t underlordID;
    underlordID.m_Value = static_cast<uint8_t>(pPlayerState->underlord());
    return underlordID;
}
