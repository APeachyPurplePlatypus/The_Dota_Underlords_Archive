// src: guess - called by CDAC_UI_Puzzle_Shop::OnUpdateLocalPlayerData (client.dll:0x1dd777); counts the local player's units with the
//      row -1, the bench.
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/client_ui_puzzle_shop.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

const int k_nBenchRow = -1;  // guess: name
const int k_nBenchSlots = 8; // guess: name

// guess: name
static inline const CMsgPublicPlayerState* GetLocalPlayerState() {
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int i = g_mapDACPublicPlayerStates.Find(slot);
    return i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
}

// client.dll:0x1dd850
void CDAC_UI_Puzzle_Shop::RefreshPlayerState() {
    if (!GetLocalPlayerState())
        return;
    int nBenchUnits = 0;
    for (const CMsgUnit& unit : GetLocalPlayerState()->units()) {
        if (unit.position().y() == k_nBenchRow)
            ++nBenchUnits;
    }
    m_bBenchFull = nBenchUnits >= k_nBenchSlots;
}
