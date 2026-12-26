// CDACPlayerState::OnItemRemoved (dac_shareddefs.cpp)
// src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::OnItemRemoved(const DACItemSlot &)" (mac552 server 0x5d8770);
//      assert site server.dll:0xde6228 (dac_shareddefs.cpp line 2076, "!pItemDef->m_pUnitDef")
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gamemodes.h"
#include "../../include/source2/server_dac_gamerules_w20.h"

void CDACPlayerState::OnItemRemoved(const DACItemSlot& slot)
{
    const DACItemDef* pItemDef = slot.m_pItemDef;

    if (g_pDACGameRules->m_pGameMode->GetGameMode() == k_EDACGameMode_Sandbox) {
        // a placeable item of the sandbox takes its units off the board with it
        if (pItemDef->m_pUnitDef) {
            int nUnitsToRemove = pItemDef->m_nUnitCount;
            for (int i = m_vecUnits.Count() - 1; i >= 0 && nUnitsToRemove > 0; i--) {
                if (m_vecUnits[i]->m_pUnitDef != pItemDef->m_pUnitDef || !m_vecUnits[i]->m_bIsPlaceableItem)
                    continue;

                RemoveUnit(m_vecUnits[i], true);
                nUnitsToRemove--;
            }
        }
    } else {
        AssertAt(!pItemDef->m_pUnitDef, DAC_SHAREDDEFS_FILE, 2076);
    }

    OnItemAddedOrRemoved();
}
