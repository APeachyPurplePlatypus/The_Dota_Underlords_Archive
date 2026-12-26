// CDACPlayerState::AddUnit (dac_shareddefs.cpp)
// src: mac552 __PRETTY_FUNCTION__ "CDACUnitState *CDACPlayerState::AddUnit(int, int, DACBoardPosition_t)" (mac552 server
//      0x5db920: same statement order); assert site server.dll:0xde61b8 (dac_shareddefs.cpp line 2319, "pUnitDef")
#include "../../include/source2/server_gamemodes.h"

// guess: name. The entity index the next unit state gets (server.dll:0x114e55c, initial value 2). A file-level static:
// the shipped code reads it before the unit list's size is written and keeps it in a volatile register, which it
// does only when the grow calls of the list cannot change it.
static int s_nNextUnitEntIndex = 2;

CDACUnitState* CDACPlayerState::AddUnit(int nUnitID, int nRank, DACBoardPosition_t position)
{
    const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
    AssertAt(pUnitDef, DAC_SHAREDDEFS_FILE, 2319);

    CDACUnitState* pUnit = new CDACUnitState();
    m_vecUnits.AddToTail(pUnit);

    int nEntIndex = s_nNextUnitEntIndex;
    s_nNextUnitEntIndex += 2;
    pUnit->m_nEntIndex = nEntIndex;
    pUnit->m_pUnitDef = pUnitDef;
    pUnit->m_Position = position;
    pUnit->m_nRank = nRank;
    pUnit->m_flHealth = 120.0f;
    pUnit->m_flMana = 100.0f;
    pUnit->m_pPlayerState = this;
    pUnit->m_nUnitsConsumed = 1;
    pUnit->m_nGoldConsumed = m_nShopCostDelta + pUnitDef->m_nGoldCost;
    pUnit->m_nUnitCapCost = pUnitDef->m_nUnitCapCost;
    pUnit->m_bIsPlaceableItem = pUnitDef->m_bIsPlaceable;
    if (pUnitDef->m_bIsUnderlord) {
        // an underlord costs neither gold nor a place under the unit cap
        pUnit->m_nGoldConsumed = 0;
        pUnit->m_nUnitCapCost = 0;
    }

    CollectSynergies(m_vecBoardSynergies, false);
    CollectSynergies(m_vecAllSynergies, true);
    FUN_32db30();
    return pUnit;
}
