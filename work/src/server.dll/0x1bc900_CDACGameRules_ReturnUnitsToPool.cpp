// src: FUN_1bc900 (server.dll; called with rcx = g_pDACGameRules from the sell / remove-unit paths 0x34d7d0,
//      0x32d820, 0x328ab3 and three times from 0x1bb38e). Class from the callers' `this`; the method name is a guess.
// Recipe: --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "../../include/source2/server_gamemodes.h"
#include "../../include/source2/server_dac_gamerules_w20.h"

// server.dll:0x1bc900 (321 B)
// Puts nCount copies of a unit back into the shared draft pool of the unit's tier.
void CDACGameRules::ReturnUnitsToPool(int nUnitID, int nCount)
{
    const DACUnitDef* pDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
    if (!pDef || pDef->m_nDraftTier < 1) {
        return;
    }
    for (int i = 0; i < nCount; ++i) {
        m_vecUnitPool[pDef->m_nDraftTier - 1].AddToTail(nUnitID);
    }
}
