#pragma once
// Finds the public state of a player. src: expanded in client.dll:0x1a0750, 0x224030 (the slot is copied before the call of
// client.dll:0x6ac3b0). guess: name
#include "source2/dac_client_player_states.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

inline const CMsgPublicPlayerState* FindPublicPlayerState(PlayerSlot_t playerSlot) {
    int i = g_mapDACPublicPlayerStates.Find(playerSlot);
    return i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
}

// src: client.dll:0x115a458, the private player states (oldest_unclaimed_reward, shop_units).
extern CUtlHashMapLarge<PlayerSlot_t, CMsgPrivatePlayerState*> g_mapDACPrivatePlayerStates;
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPrivatePlayerState*>::Find(const PlayerSlot_t&) const;

// The states of the player at this client. src: expanded twice each in client.dll:0x1dd850 and 0x1fc2e0. guess: names
inline const CMsgPublicPlayerState* GetLocalPlayerState() {
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int i = g_mapDACPublicPlayerStates.Find(slot);
    return i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
}

inline const CMsgPrivatePlayerState* GetLocalPrivatePlayerState() {
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int i = g_mapDACPrivatePlayerStates.Find(slot);
    return i != -1 ? g_mapDACPrivatePlayerStates[i] : nullptr;
}

const int k_nBenchRow = -1;  // guess: name
const int k_nBenchSlots = 8; // guess: name

// src: expanded in client.dll:0x15ada0, 0x1fc1c0, 0x1fc2e0, 0x1fc5d0. guess: name
inline int CountBenchUnits(const CMsgPublicPlayerState* pPlayerState) {
    int nCount = 0;
    if (pPlayerState) {
        for (const CMsgUnit& unit : pPlayerState->units()) {
            if (unit.position().y() == k_nBenchRow)
                ++nCount;
        }
    }
    return nCount;
}
