// src: str "%d " (server.dll:0xd1ff38), str "FindUnitsInCellRange" (server.dll:0xd20eb8);
//      macOS build signatures (work/notes/cross-platform-views-g6.md 4.2-4.3);
//      schema CBaseEntity, CDAC_NPC, CDACGameRules (work/schemas/server.dll.json).
// Authentic /GL LTCG unit-search group (game code, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast):
//   - server.dll:0x0ca640 (1,161 B, 7 chunks) FUN_0ca640 (UnitFilter, already matched)
//   - server.dll:0x1f5360 (  503 B, 3 chunks) FUN_1f5360 (FilterUnitsByCellRange)
//   - server.dll:0x0cae00 (  478 B, 5 chunks) FindUnits
//   - server.dll:0x0cb4f0 (  533 B, 3 chunks) FindUnitsInRadius
// Including 0x0ca640_UnitFilter.cpp lets /GL eliminate the unused nTypeFilter (r8d) argument cleanly,
// and instantiating CSchemaUtlVectorManipulator keeps CUtlVector<CDAC_NPC*>::InsertMultipleBefore (0xc3650) out of line.

#include <stdlib.h>

#include "../server.dll/0x0ca640_UnitFilter.cpp"
#include "../server.dll/include/dac_unit_search.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/tier1/utlstringbuilder.h"

template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

// src: guess - per-unit predicate for server.dll:0x1f5360 (FilterUnitsByCellRange)
inline bool IsUnitOutsideCellRange(CDAC_NPC* pUnit, const DACCellRangeFilter_t& filter)
{
    if (FUN_0ca640(pUnit, filter.m_nTeamFilter, filter.m_nTypeFilter, filter.m_nFlagFilter, filter.m_nTeam) != 0)
        return true;
    DACBoardCell_t cell = WorldToBoardCell(pUnit->m_pGameSceneNode->GetAbsOrigin());
    if (abs(filter.m_Cell.m_nRow - cell.m_nRow) > filter.m_nCellRange)
        return true;
    if (abs(filter.m_Cell.m_nColumn - cell.m_nColumn) > filter.m_nCellRange)
        return true;
    return false;
}

// src: guess - removes units failing UnitFilter or outside the board cell range (server.dll:0x1f5360, 503 B, 3 chunks)
void FUN_1f5360(CUtlVector<CDAC_NPC*>& vecUnits, const DACCellRangeFilter_t& filter)
{
    for (int i = 0; i < vecUnits.Count(); ++i) {
        if (IsUnitOutsideCellRange(vecUnits[i], filter)) {
            vecUnits.Remove(i);
            --i;
        }
    }
}

// src: guess - FindUnits over all active NPCs, sorted by find rules (server.dll:0x0cae00, 478 B, 5 chunks)
CUtlVector<CDAC_NPC*> FindUnits(int nTeam, int nTeamFilter, int nTypeFilter, int nFlagFilter,
                                Vector vecSortRelativePosition, EUnitFindOrder nOrder)
{
    CUtlVector<CDAC_NPC*> vecUnits;
    vecUnits = g_DACActiveNPCs;
    for (int i = 0; i < vecUnits.Count(); ++i) {
        if (FUN_0ca640(vecUnits[i], nTeamFilter, nTypeFilter, nFlagFilter, nTeam) != 0) {
            vecUnits.Remove(i);
            --i;
        }
    }
    SortUnitsVectorByFindRules(&vecUnits, nOrder, vecSortRelativePosition);
    if (g_pDACGameRules->m_OpaqueRuleState300[0] != 0) {
        CUtlStringBuilder str;
        CDAC_NPC** pEnd = vecUnits.Base() + vecUnits.Count();
        for (CDAC_NPC** pp = vecUnits.Base(); pp != pEnd; ++pp) {
            int32_t nIdx;
            (*pp)->QueryEntIndex(&nIdx);
            str.AppendFormat("%d ", nIdx);
        }
    }
    return vecUnits;
}

// src: guess - name of the filter record of 0x0cb4f0. The parallel case is server.dll:0x1f5360, which gets such a record by pointer and runs the
// same loop with a cell range. The shipped 0x0cb4f0 copies the origin before the loop (0x0cb57b), as a record that holds it by value does; four forms
// with the test written out in the loop do not match.
struct DACRadiusFilter_t {
    int m_nTeamFilter;
    int m_nTypeFilter;
    int m_nFlagFilter;
    int m_nTeam;
    Vector m_vecOrigin;
    float m_flRadiusSqr;

    DACRadiusFilter_t(int nTeamFilter, int nTypeFilter, int nFlagFilter, int nTeam,
                      const Vector& vecOrigin, float flRadiusSqr)
        : m_nTeamFilter(nTeamFilter)
        , m_nTypeFilter(nTypeFilter)
        , m_nFlagFilter(nFlagFilter)
        , m_nTeam(nTeam)
        , m_vecOrigin(vecOrigin)
        , m_flRadiusSqr(flRadiusSqr)
    {
    }

    bool operator()(CDAC_NPC* pUnit) const
    {
        if (FUN_0ca640(pUnit, m_nTeamFilter, m_nTypeFilter, m_nFlagFilter, m_nTeam) != 0)
            return true;
        const Vector& vecPos = pUnit->m_pGameSceneNode->GetAbsOrigin();
        float dx = m_vecOrigin.x - vecPos.x;
        float dy = m_vecOrigin.y - vecPos.y;
        float dz = m_vecOrigin.z - vecPos.z;
        return (dy * dy + dx * dx + dz * dz) > m_flRadiusSqr;
    }
};

template <typename Pred>
inline void FilterUnitsByPred(CUtlVector<CDAC_NPC*>& vecUnits, const Pred& pred)
{
    for (int i = 0; i < vecUnits.Count(); ++i) {
        if (pred(vecUnits[i])) {
            vecUnits.Remove(i);
            --i;
        }
    }
}

// src: guess - FindUnitsInRadius over all active NPCs (server.dll:0x0cb4f0, 533 B, 3 chunks)
CUtlVector<CDAC_NPC*> FindUnitsInRadius(int nTeam, const Vector& vecOrigin, int nRadius)
{
    float flRadiusSqr = static_cast<float>(nRadius * nRadius);
    CUtlVector<CDAC_NPC*> vecUnits;
    vecUnits = g_DACActiveNPCs;
    FilterUnitsByPred(vecUnits, DACRadiusFilter_t(2, 0x37, 0x400000, nTeam, vecOrigin, flRadiusSqr));
    SortUnitsVectorByFindRules(&vecUnits, FIND_ANY_ORDER, vecOrigin);
    return vecUnits;
}
