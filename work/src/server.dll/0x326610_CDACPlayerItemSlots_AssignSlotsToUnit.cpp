// game/shared/dac/dac_shareddefs.cpp, continued: CDACPlayerItemSlots batch slot assignment.
// src: guess - CDACPlayerItemSlots_AssignSlotsToUnit (server.dll:0x326610, 284 B, 6 chunks);
//      updates m_nAssignedUnitEntIndex for each valid non-empty slot index in vecSlotIndices
//      and refreshes synergies on each linked parent player when any slot changed.
#include "0x3256f0_dac_shareddefs_PlayerComponents.cpp"

void CDACPlayerItemSlots_AssignSlotsToUnit(CDACPlayerItemSlots* pSlots, const CUtlVector<int>& vecSlotIndices, int nEntIndex)
{
    bool bChanged = false;
    for (int nSlotIndex : vecSlotIndices) {
        if (pSlots->m_vecItemSlots.IsValidIndex(nSlotIndex)) {
            DACItemSlot& slot = pSlots->m_vecItemSlots[nSlotIndex];
            if (slot.m_pItemDef && slot.m_nAssignedUnitEntIndex != nEntIndex) {
                slot.m_nAssignedUnitEntIndex = nEntIndex;
                bChanged = true;
            }
        }
    }

    if (bChanged) {
        CUtlVector<CDACPlayerState*> vecPlayers = pSlots->GetParentPlayers();
        for (CDACPlayerState* pPlayer : vecPlayers) {
            pPlayer->CollectSynergies(pPlayer->m_vecBoardSynergies, false);
            pPlayer->CollectSynergies(pPlayer->m_vecAllSynergies, true);
            pPlayer->FUN_32db30();
        }
    }
}
