// src: calls 0x1f3850 (the talents of a player state), 0x1c6e80 (CDACGameRules::RemoveAllUnits) and 0x326880
//      (CDACPlayerItemSlots::RemoveItem), in the pattern of CDAC_GM_Tutorial::ResetPlayer (server.dll:0x21fd60); callers
//      server.dll:0x2133f0 and 0x3240d7. guess: name.
#include "source2/server_gamemodes.h"
#include "source2/server_dac_gamerules_w20.h"

static inline CDACPlayerState* ClearPlayerTalents(PlayerSlot_t slot) {
    CDACPlayerState* pState = g_pDACGameRules->GetPlayerStateForModify(slot);
    if (pState) {
        pState->m_vecTalents.PurgeAndDeleteElements();
        pState->m_vecTalentsSelected.RemoveAll();
    }
    return pState;
}

// server.dll:0x323f60 (280 B), link-time group of one member: the object build stores 0 to m_vecTalentsSelected.m_Size before it
// loads g_pDACGameRules for RemoveAllUnits, the shipped code and the link load first.
void ResetPlayerUnitsTalentsAndItems(PlayerSlot_t slot) {
    ClearPlayerTalents(slot);

    g_pDACGameRules->RemoveAllUnits(slot);

    CDACPlayerState* pState = ClearPlayerTalents(slot);
    if (!pState)
        return;

    CDACPlayerItemSlots* pItemSlots = pState->m_pItemSlots;
    for (int i = 0; i < pItemSlots->m_vecItemSlots.Count(); ++i) {
        if (pItemSlots->m_vecItemSlots[i].m_pItemDef) {
            pItemSlots->m_vecItemSlots[i].m_nAssignedUnitEntIndex = 0;
            pItemSlots->RemoveItem(i);
        }
    }
}
