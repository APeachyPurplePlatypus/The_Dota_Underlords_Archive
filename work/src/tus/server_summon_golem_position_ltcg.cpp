// src: RTTI CDAC_Ability_Anessix_SummonGolem (slot 220)
// FindUnits does not read its unit type filter, so the shipped caller does not pass it; the included source holds its body.
#include "server_find_units_callers_ltcg.cpp"
#include "source2/server_dac_ability_summon_golem.h"

const int k_nEnemyTeam = 2;                 // guess: name
const int k_nAllUnitTypes = 0x37;           // guess: name
const int k_nGolemUnitFlags = 0x400000;     // guess: name
const int k_nGolemSearchRange = 3;          // guess: name

// server.dll:0x360a00 (1021 B): a free cell near the farthest enemy that is a unit of its own, or near the caster when there is none.
Vector CDAC_Ability_Anessix_SummonGolem::GetCastTargetPosition()
{
    Vector vecTarget = GetAbilityCaster(this)->m_pGameSceneNode->GetAbsOrigin();
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(GetAbilityCaster(this)->m_iTeamNum, k_nEnemyTeam, k_nAllUnitTypes, k_nGolemUnitFlags,
                                                 GetAbilityCaster(this)->m_pGameSceneNode->GetAbsOrigin(), FIND_FARTHEST);
    if (vecEnemies.Count() != 0) {
        for (CDAC_NPC* pEnemy : vecEnemies) {
            if (IsRegularSummon(pEnemy))
                continue;
            vecTarget = pEnemy->m_pGameSceneNode->GetAbsOrigin();
            break;
        }
    }

    const CDAC_PathfindingCell* pOpenCell = g_DACPathfinder.FindOpenCell(vecTarget, k_nGolemSearchRange, DACCellSearchOptions_t());
    if (pOpenCell)
        return BoardPositionToWorld(pOpenCell->m_Position);
    return vec3_invalid;
}
