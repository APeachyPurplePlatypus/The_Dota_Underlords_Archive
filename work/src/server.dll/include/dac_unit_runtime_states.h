#pragma once
// What the members of DACUnitRuntime ask about their unit. Define GAME_DLL before the first include (server_timers.h).
// src: server.dll:0x2c3ae0, 0x2c42e0 (all expanded inline); schema enum modifierstate. guess: names
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/dac_modifier.h"
#include "dac_modifier_events.h"
#include "dac_unit_runtime_cell.h"

inline bool HasState(const CDAC_NPC* pUnit, modifierstate eState) { return ((uint64_t)pUnit->m_nUnitState64 >> eState) & 1; }

// The unit passes through others and takes no cell. guess: name
inline bool MovesFreely(const CDAC_NPC* pUnit)
{
    const uint64_t nFree = (1ull << MODIFIER_STATE_NO_UNIT_COLLISION) | (1ull << MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION);
    return (pUnit->m_nUnitState64 & nFree) == nFree;
}

inline bool CanUnitMove(const CDAC_NPC* pUnit)
{
    const DACUnitDef* pDefinition = g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(pUnit->m_nUnitID) : nullptr;
    return !pDefinition->m_bDisableMovement;
}

inline void ReserveCell(CDAC_NPC* pUnit, const CDAC_PathfindingCell* pCell)
{
    ReserveCellForUnit(pUnit, BoardPositionToWorld(pCell->m_Position), -1.0f);
}

inline bool DACUnitRuntime::CanMove()
{
    return m_pUnit->IsAlive() && !HasState(m_pUnit, MODIFIER_STATE_STUNNED) && CanUnitMove(m_pUnit) && !HasState(m_pUnit, MODIFIER_STATE_ROOTED);
}
