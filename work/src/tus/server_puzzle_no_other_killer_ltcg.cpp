// src: RTTI CDAC_Modifier_Puzzle_NoOtherKillerWinCondition; keys "isBarricade" and "increases_kill_counts" of the unit definitions
// Object build: a saved register holds the vtable of the unit over the call of 0x2a4660; the shipped code keeps it in r10, as in the included source.
#include "server_modifier_active_units_ltcg.cpp"
#include "../server.dll/include/gm1_dac_unit_def.h"
#include "source2/server_dac_modifier_puzzle_no_other_killer.h"

// server.dll:0x2f32f0 (1133 B, ON_DEATH). The puzzle is lost, and the whole team dies, when its unit dies or another unit gets a kill that counts.
CModifierFunctionResult CDAC_Modifier_Puzzle_NoOtherKillerWinCondition::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pDead = ToDACNPC(EntityFromHandle(params.hunit));
    const DACUnitDef* pUnitDef;
    bool bPuzzleIsLost = (pDead && pDead == GetModifierParent(this))
        || (ToDACNPC(EntityFromHandle(params.hattacker)) != GetModifierParent(this)
            && !ToDACNPC(EntityFromHandle(params.hunit))->InSameTeam(GetModifierParent(this))
            && !GetUnitDef(ToDACNPC(EntityFromHandle(params.hunit)))->m_bIsBarricade
            && (pUnitDef = GetUnitDef(ToDACNPC(EntityFromHandle(params.hunit)))) != nullptr && pUnitDef->m_bIncreasesKillCounts);
    if (bPuzzleIsLost) {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (pUnit->IsAlive() && pUnit->InSameTeam(GetParent()))
                FUN_2bce50(pUnit);
        }
    }
    return 0.0f;
}
