// src: str "SortUnitsVectorByFindRules" (server.dll:0xd20e68), str "vecSortRelativePosition != vec3_invalid"
//      (server.dll:0xd20e88); mac552 __PRETTY_FUNCTION__ "void SortUnitsVectorByFindRules(CUtlVector<CDAC_NPC *> *,
//      EUnitFindOrder, Vector)" (mac 0x352270).
// Order of a unit search result (server.dll:0xcaba0, 605 B, 5 chunks) with its summon comparator (0xcaad0) and the
// std::sort instantiations of its distance lambda (0x201190 / 0x205ab0 / 0x205cb0 / 0x208f30).
// Recipe: game area, toolset 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <algorithm>
#include "include/dac_unit_search.h"

// The summon-owner handle resolves.
// src: macOS build: out-of-line `bool F(CDAC_NPC*)` (mac 0x574f30), expanded at both uses in server.dll:0xcaad0
// guess: function name
inline bool DACUnit_IsSummoned(CDAC_NPC* pUnit)
{
    return EntityFromHandle(pUnit->m_hSummonOwner) != nullptr;
}

// server.dll:0xcaad0 (201 B leaf, no unwind data): CUtlVector::Sort order, ordinary summons after everything else
// (mac 0x4448d0: `F(p) && !p->m_bSpecialSummon` for both sides).
// guess: function name
static int __cdecl SortUnitsSummonsLast(CDAC_NPC* const* ppLeft, CDAC_NPC* const* ppRight)
{
    bool bLeftSummon = DACUnit_IsSummoned(*ppLeft) && !(*ppLeft)->m_bSpecialSummon;
    bool bRightSummon = DACUnit_IsSummoned(*ppRight) && !(*ppRight)->m_bSpecialSummon;
    if (bLeftSummon == bRightSummon)
        return 0;
    if (!bLeftSummon && bRightSummon)
        return -1;
    return 1;
}

// server.dll:0xcaba0. FIND_ANY_ORDER: shuffle, then summons last; otherwise by 2D distance from the position.
void SortUnitsVectorByFindRules(CUtlVector<CDAC_NPC*>* pvecUnits, EUnitFindOrder nOrder, Vector vecSortRelativePosition)
{
    if (pvecUnits->Count() < 2)
        return;
    if (nOrder == FIND_ANY_ORDER) {
        int nCount = pvecUnits->Count();
        for (int i = 0; i < nCount; i++) {
            int j = RandomInt(i, nCount - 1);
            if (i != j)
                V_swap((*pvecUnits)[i], (*pvecUnits)[j]);
        }
        // The comparator reaches Sort through a named pointer: shipped expands it in the bubble-sort fallback only
        // after the element addresses were formed (`lea rbx,[rax+r8*8]; lea rdi,[rax+r8*8]` server.dll 0xcac79).
        // Passing the function name directly keeps the vector base in a register instead (25 differences).
        int (__cdecl* pfnSort)(CDAC_NPC* const*, CDAC_NPC* const*) = SortUnitsSummonsLast;
        pvecUnits->Sort(pfnSort);
        return;
    }
    DAC_GM_ASSERT(vecSortRelativePosition != vec3_invalid, "SortUnitsVectorByFindRules");
    if (vecSortRelativePosition == vec3_invalid)
        return;
    // The lambda takes its elements by reference (the insertion sort 0x205ab0 loads *_First after the first
    // origin update) and has one return (0x208f30: `xor eax,eax ... seta al; mov ecx,eax`).
    std::sort(pvecUnits->Base(), pvecUnits->Base() + pvecUnits->Count(),
              [vecSortRelativePosition, nOrder](CDAC_NPC* const& pLeft, CDAC_NPC* const& pRight) {
                  const Vector& vecLeft = pLeft->m_pGameSceneNode->GetAbsOrigin();
                  float flLeftX = vecLeft.x - vecSortRelativePosition.x;
                  float flLeftY = vecLeft.y - vecSortRelativePosition.y;
                  float flLeft = flLeftX * flLeftX + flLeftY * flLeftY;
                  const Vector& vecRight = pRight->m_pGameSceneNode->GetAbsOrigin();
                  float flRightX = vecRight.x - vecSortRelativePosition.x;
                  float flRightY = vecRight.y - vecSortRelativePosition.y;
                  float flRight = flRightX * flRightX + flRightY * flRightY;
                  return nOrder == FIND_CLOSEST ? flLeft < flRight : flLeft > flRight;
              });
}
