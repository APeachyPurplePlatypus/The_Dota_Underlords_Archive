// src: RTTI CDAC_Ability (slot 270)
// FindUnits does not read its unit type filter, so the shipped caller does not pass it; the included source holds its body.
#include "server_find_units_callers_ltcg.cpp"
#include "../server.dll/include/dac_board_placement.h"

CDAC_NPC* GetCasterOfAbility(const CDAC_Ability* pAbility); // src: server.dll:0x0cc320; guess: name

// server.dll:0x0cfba0 (1282 B): adds a modifier to the units in the cells around the caster. The first radius counts along the row.
void CDAC_Ability::AddModifierToUnitsInRowRange(int nRowRadius, int nColumnRadius, const char* pszModifierName, KeyValues* pModifierKV,
                                                int nTargetTeam, int nTargetType, int nTargetFlags)
{
    const DACBoardCell_t casterCell = WorldToBoardCell(GetAbilityCaster(this)->m_pGameSceneNode->GetAbsOrigin());
    CUtlVector<CDAC_NPC*> vecUnits =
        FindUnits(GetAbilityCaster(this)->m_iTeamNum, nTargetTeam, nTargetType, nTargetFlags, vec3_invalid, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        const DACBoardCell_t unitCell = WorldToBoardCell(pUnit->m_pGameSceneNode->GetAbsOrigin());
        if (abs(casterCell.m_nColumn - unitCell.m_nColumn) <= nRowRadius && abs(casterCell.m_nRow - unitCell.m_nRow) <= nColumnRadius)
            pUnit->AddNewModifier(GetCasterOfAbility(this), this, pszModifierName, pModifierKV, false);
    }
}
