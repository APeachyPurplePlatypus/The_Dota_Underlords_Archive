// src: caller server.dll:0x329c10 (free bench place); schema CDACUnitState::m_Position; unit definition key "isUnderlord"
#include "../../include/source2/dac_definitions.h"
#include "../../include/source2/dac_unit_state.h"
#include "../../include/source2/server_gamemodes.h"

// server.dll:0x328e50 (294 B)
void CDACPlayerState::CollectUnitPositions(DACUnitPositions_t* pPositionsOut) const
{
    pPositionsOut->m_vecPositions.RemoveAll();
    for (const CDACUnitState* pUnit : m_vecUnits) {
        pPositionsOut->m_vecPositions.AddToTail(pUnit->m_Position);
        if (pUnit->m_pUnitDef->m_bIsUnderlord)
            ++pPositionsOut->m_nUnderlords;
    }
}
