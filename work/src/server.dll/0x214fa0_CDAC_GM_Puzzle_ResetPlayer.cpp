// src: RTTI CDAC_GM_Puzzle (server.dll vtable slot 38; siblings CDAC_GM_Sandbox 0x2177c0, CDAC_GM_Tutorial 0x21fd60);
//      str "CDACPlayerItemSlots::RemoveItem" (callee 0x326880), "CDACPlayerState::RemoveUnit" (inside callee 0x1c6e80).
// Recipe: --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src

#include "source2/server_gamemodes.h"
#include "source2/server_dac_gamerules_w20.h"

// src: guess - fetches a mutable player state via GetPlayerState and increments its change counter
//      (delegating to GetPlayerState rather than duplicating the loop matches both Sandbox 0x2177c0 and Puzzle 0x214fa0).
static inline CDACPlayerState* GetMutablePlayerState(CDACGameRules* pRules, PlayerSlot_t slot)
{
    CDACPlayerState* pPlayer = pRules->GetPlayerState(slot);
    if (pPlayer) {
        ++pPlayer->m_nChangeNumber;
    }
    return pPlayer;
}

// server.dll:0x214fa0 (314 B, 8-chunk chain)
// Resets the puzzle's human player back to an empty state: clears talents, item slots, all units, then talents again.
void CDAC_GM_Puzzle::ResetPlayer(CDACPlayerState* pPlayer)
{
    if (!pPlayer) {
        return;
    }
    if (m_unHumanPlayerSlot != pPlayer->m_unPlayerSlot.m_Data) {
        return;
    }

    CDACPlayerState* pState = GetMutablePlayerState(g_pDACGameRules, PlayerSlot_t{m_unHumanPlayerSlot});
    if (pState) {
        pState->m_vecTalents.PurgeAndDeleteElements();
        pState->m_vecTalentsSelected.RemoveAll();

        CDACPlayerItemSlots* pItemSlots = pState->m_pItemSlots;
        for (int i = 0; i < pItemSlots->m_vecItemSlots.Count(); ++i) {
            if (pItemSlots->m_vecItemSlots[i].m_pItemDef) {
                pItemSlots->m_vecItemSlots[i].m_nAssignedUnitEntIndex = 0;
                pItemSlots->RemoveItem(i);
            }
        }
    }

    g_pDACGameRules->RemoveAllUnits(PlayerSlot_t{m_unHumanPlayerSlot});

    pState = GetMutablePlayerState(g_pDACGameRules, PlayerSlot_t{m_unHumanPlayerSlot});
    if (pState) {
        pState->m_vecTalents.PurgeAndDeleteElements();
        pState->m_vecTalentsSelected.RemoveAll();
    }
}
