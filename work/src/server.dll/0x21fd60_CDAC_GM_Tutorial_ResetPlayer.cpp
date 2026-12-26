// src: RTTI CDAC_GM_Tutorial (server.dll vtable slot 38; siblings CDAC_GM_Sandbox 0x2177c0, CDAC_GM_Puzzle 0x214fa0);
//      str "CDACPlayerItemSlots::RemoveItem" (callee 0x326880), "CDACPlayerState::RemoveUnit" (inside callee 0x1c6e80).
// Recipe: --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "../../include/source2/server_gamemodes.h"
#include "../../include/source2/server_dac_gamerules_w20.h"

// server.dll:0x21fd60 (323 B)
// Puts the tutorial's human player back to an empty state: talents, item slots, then every unit.
void CDAC_GM_Tutorial::ResetPlayer(CDACPlayerState* pPlayer)
{
    if (!pPlayer) {
        return;
    }
    PlayerSlot_t slot{pPlayer->m_unPlayerSlot};
    if (m_unHumanPlayerSlot != slot.m_Data) {
        return;
    }

    CDACPlayerState* pState = g_pDACGameRules->GetPlayerStateForModify(slot);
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

    g_pDACGameRules->RemoveAllUnits(slot);

    // The talents are cleared once more after the units are gone.
    pState = g_pDACGameRules->GetPlayerStateForModify(slot);
    if (pState) {
        pState->m_vecTalents.PurgeAndDeleteElements();
        pState->m_vecTalentsSelected.RemoveAll();
    }
}
