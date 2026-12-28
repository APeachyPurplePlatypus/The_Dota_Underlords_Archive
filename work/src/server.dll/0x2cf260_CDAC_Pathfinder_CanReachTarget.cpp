// Whether a unit can get close enough to its target to act on it.
// src: RTTI CDAC_Pathfinder (global 0x12751d0); schema enum modifierstate; called at 0x2d1242 and in 0x35eb70
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "include/dac_unit_runtime_states.h"
#include "include/dac_board_grid.h"
#include "source2/mathlib/vector_inlines.h"

int FUN_2b0a60(CDAC_NPC* pUnit);                    // src: server.dll:0x2b0a60, the attack range in cells
float GetUnitPathLength(const DACUnitPath_t* pPath); // src: server.dll:0x2d2e20 guess: name

static const int CELL_SEARCH_SORT_BY_DISTANCE = 2; // src: guess - the search at 0x2d19b0 gets the place of the unit with it

// src: the same by-value origin starts a search in server_find_units_callers_ltcg.cpp. guess: name
static inline Vector CopyEntityAbsOrigin(const CDAC_NPC* pUnit) { return UnitOrigin(pUnit); }

// server.dll:0x2cf260 (725 B). guess: names
bool CDAC_Pathfinder::CanReachTarget(CDAC_NPC* unit, CDAC_NPC* target, bool movesFreely, int* distance)
{
    if (HasState(unit, MODIFIER_STATE_ROOTED) && !unit->IsTargetInRange(target, -1))
        return false;

    const bool bWantsDistance = distance != nullptr;
    if (!distance && unit->IsTargetInRange(target, -1))
        return true;

    if (!unit->m_pFollowTarget && (movesFreely || HasState(unit, MODIFIER_STATE_NO_UNIT_COLLISION))) {
        DACCellSearchOptions_t options(CopyEntityAbsOrigin(unit));
        options.m_nFlags = CELL_SEARCH_SORT_BY_DISTANCE;
        const CDAC_PathfindingCell* pCell = FindOpenCell(UnitOrigin(target), FUN_2b0a60(unit), options);
        if ((pCell && !pCell->m_bReserved) || HasState(unit, MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION)) {
            if (distance)
                *distance = (int)(UnitOrigin(unit) - UnitOrigin(target)).Length();
            return true;
        }
    }

    DACUnitPath_t path(unit);
    const EDACPathResult eResult = FindPath(&path, unit, target, false, bWantsDistance);
    const bool bReachable = eResult == k_EDACPathResult_Found || eResult == k_EDACPathResult_NoMoveNeeded;
    if (bReachable && distance)
        *distance = (int)GetUnitPathLength(&path);
    path.Clear();
    return bReachable;
}
