// src: RTTI CDAC_Ability_DragonKnight_BreatheFire (0x0de540), CDAC_TargetDummyTauntOld (0x0f2540),
//      CDAC_Ability_Enchantress_NaturesAttendants (0x0d54d0), CDAC_Ability_Slark_DarkPact (0x0e75c0),
//      CDAC_Ability_Tidehunter_Ravage (0x0f47f0), CDAC_Ability_ShadowFiend_Requiem (0x0f7a00),
//      CDAC_Necrophos_DeathPulse (0x10cfb0), CDAC_Ability_SandKing_BurrowStrike (0x103410),
//      CDAC_Ability_Jull_Beeftron (0x3966e0);
//      str "FindUnitsInCellRange" (0x0cb2d0), "SortUnitsVectorByFindRules" (0x0caba0).
// Authentic /GL LTCG unit-search caller group (game code, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast
// /volatileMetadata- /Iwork/include):
// Including FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules lets MSVC whole-program escape analysis
// prove that the returned CUtlVector<CDAC_NPC*> does not escape, eliding dead stores in each caller's inline
// ~CUtlVector while varied caller arguments keep all FindUnitsInCellRange parameters live.

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "source2/server_dac_ability_cast.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

static inline const Vector& EntityAbsOrigin(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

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

// src: guess - removes units failing UnitFilter or outside the board cell range (server.dll:0x1f5360)
void FUN_1f5360(CUtlVector<CDAC_NPC*>& vecUnits, const DACCellRangeFilter_t& filter)
{
    for (int i = 0; i < vecUnits.Count(); ++i) {
        if (IsUnitOutsideCellRange(vecUnits[i], filter)) {
            vecUnits.Remove(i);
            --i;
        }
    }
}

// ---- CDAC_Ability_Jull_Beeftron (server.dll:0x3966e0, keeps nTypeFilter live alongside 0x37 callers) ----
class CDAC_Ability_Jull_Beeftron : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// src: guess - castable when at least one enemy is within 1 cell of the caster.
bool CDAC_Ability_Jull_Beeftron::CheckCastCondition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() != 0;
}

// ---- CDAC_Ability_DragonKnight_BreatheFire (server.dll:0x0de540, 660 B, vtable slot 218) ----
class CDAC_Ability_DragonKnight_BreatheFire : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    CUtlVector<int32_t> m_vecStartRadius;     // +0x538 ("start_radius")
    CUtlVector<int32_t> m_vecEndRadius;       // +0x550 ("end_radius")
    CUtlVector<int32_t> m_vecDamage;          // +0x568 ("damage")
    CUtlVector<int32_t> m_vecSpeed;           // +0x580 ("speed")
    CUtlVector<int32_t> m_vecRange;           // +0x598 ("range")
    CUtlVector<int32_t> m_vecAttackReduction; // +0x5b0 ("attack_reduction")
    CUtlVector<float> m_vecDuration;          // +0x5c8 ("duration")
    Vector m_vStartPos;                       // +0x5e0
};
static_assert(offsetof(CDAC_Ability_DragonKnight_BreatheFire, m_vecRange) == 0x598,
              "CDAC_Ability_DragonKnight_BreatheFire::m_vecRange offset");

// src: guess - find enemies within range cells, preferring caster's current enemy if castable and in range.
void* CDAC_Ability_DragonKnight_BreatheFire::FindBestTarget()
{
    int32_t nRange = GetLevelSpecialValue(m_vecRange, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRange,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);

    if (vecUnits.Count() == 0)
        return nullptr;

    CDAC_NPC* pTarget = GetAbilityCaster(this)->GetCurrentEnemy();
    if (CanCastOnTarget(pTarget) && vecUnits.Find(pTarget) >= 0)
        return pTarget;

    return vecUnits[0];
}

// ---- CDAC_TargetDummyTauntOld (server.dll:0x0f2540, 412 B, vtable slot 236) ----
class CDAC_TargetDummyTauntOld : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// src: guess - castable when at least one enemy matching flag 0x10 is within 1 cell of the caster.
bool CDAC_TargetDummyTauntOld::CheckCastCondition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0x10,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_Enchantress_NaturesAttendants (server.dll:0x0d54d0, 472 B, vtable slot 236) ----
class CDAC_Ability_Enchantress_NaturesAttendants : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<float> m_vecHealInterval; // +0x538 ("heal_interval")
    CUtlVector<float> m_vecHeal;         // +0x550 ("heal")
    CUtlVector<int32_t> m_vecRadius;     // +0x568 ("radius")
    CUtlVector<float> m_vecDuration;     // +0x580 ("duration")
    CUtlVector<int32_t> m_vecWispCount;  // +0x598 ("wisp_count")
};
static_assert(offsetof(CDAC_Ability_Enchantress_NaturesAttendants, m_vecRadius) == 0x568,
              "CDAC_Ability_Enchantress_NaturesAttendants::m_vecRadius offset");

// src: guess - castable when at least one ally matching flag 0x40 is within radius cells of the caster.
bool CDAC_Ability_Enchantress_NaturesAttendants::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        1,
        0x37,
        0x40,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_Slark_DarkPact (server.dll:0x0e75c0, 472 B, vtable slot 236; ICF with Enno_PoisonSpin) ----
class CDAC_Ability_Slark_DarkPact : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<float> m_vecDelay;          // +0x538 ("delay")
    CUtlVector<int32_t> m_vecRadius;       // +0x550 ("radius")
    CUtlVector<int32_t> m_vecTotalDamage;  // +0x568 ("total_damage")
    CUtlVector<int32_t> m_vecTotalPulses;  // +0x580 ("total_pulses")
    CUtlVector<int32_t> m_vecSelfHarmPct;  // +0x598 ("self_harm_pct")
    CUtlVector<float> m_vecPulseInterval;  // +0x5b0 ("pulse_interval")
};
static_assert(offsetof(CDAC_Ability_Slark_DarkPact, m_vecRadius) == 0x550,
              "CDAC_Ability_Slark_DarkPact::m_vecRadius offset");

// src: guess - castable when at least one enemy is within radius cells of the caster.
bool CDAC_Ability_Slark_DarkPact::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_Tidehunter_Ravage (server.dll:0x0f47f0, 472 B, vtable slot 236) ----
class CDAC_Ability_Tidehunter_Ravage : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<int32_t> m_vecDamage;          // +0x538 ("damage")
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x550 ("projectile_speed")
    CUtlVector<int32_t> m_vecCells;           // +0x568 ("cells")
    CUtlVector<float> m_vecDuration;          // +0x580 ("duration")
};
static_assert(offsetof(CDAC_Ability_Tidehunter_Ravage, m_vecCells) == 0x568,
              "CDAC_Ability_Tidehunter_Ravage::m_vecCells offset");

// src: guess - castable when at least one enemy matching flag 0x400000 is within cells of the caster.
bool CDAC_Ability_Tidehunter_Ravage::CheckCastCondition()
{
    int32_t nCells = GetLevelSpecialValue(m_vecCells, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nCells,
        2,
        0x37,
        0x400000,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_ShadowFiend_Requiem (server.dll:0x0f7a00, 472 B, vtable slot 236) ----
class CDAC_Ability_ShadowFiend_Requiem : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<int32_t> m_vecRadius;         // +0x538 ("radius")
    CUtlVector<int32_t> m_vecLineWidthStart; // +0x550 ("line_width_start")
    CUtlVector<int32_t> m_vecLineWidthEnd;   // +0x568 ("line_width_end")
    CUtlVector<int32_t> m_vecSpeed;          // +0x580 ("speed")
    CUtlVector<int32_t> m_vecDamage;         // +0x598 ("damage")
};
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_vecRadius) == 0x538,
              "CDAC_Ability_ShadowFiend_Requiem::m_vecRadius offset");

// src: guess - castable when at least one enemy is within radius cells of the caster.
bool CDAC_Ability_ShadowFiend_Requiem::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Necrophos_DeathPulse (server.dll:0x10cfb0, 472 B, vtable slot 236) ----
class CDAC_Necrophos_DeathPulse : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<int32_t> m_vecDamage;          // +0x538 ("damage")
    CUtlVector<int32_t> m_vecHeal;            // +0x550 ("heal")
    CUtlVector<int32_t> m_vecRadius;          // +0x568 ("radius")
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x580 ("projectile_speed")
};
static_assert(offsetof(CDAC_Necrophos_DeathPulse, m_vecRadius) == 0x568,
              "CDAC_Necrophos_DeathPulse::m_vecRadius offset");

// src: guess - castable when at least one other unit (ally or enemy besides caster) is within radius cells.
bool CDAC_Necrophos_DeathPulse::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        3,
        0x37,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 1;
}

// ---- CDAC_Ability_SandKing_BurrowStrike (server.dll:0x103410, 488 B, vtable slot 218) ----
class CDAC_Ability_SandKing_BurrowStrike : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    CUtlVector<int32_t> m_vecDistanceCells; // +0x538 ("distance_cells")
    CUtlVector<int32_t> m_vecDamage;        // +0x550 ("damage")
    CUtlVector<int32_t> m_vecWidth;         // +0x568 ("width")
    CUtlVector<int32_t> m_vecSpeed;         // +0x580 ("speed")
    CUtlVector<float> m_vecStunDuration;    // +0x598 ("stun_duration")
    CUtlVector<float> m_vecAnimTime;        // +0x5b0 ("anim_time")
    CDAC_NPC* m_pBestTarget;                // +0x5c8 (src: guess - cached target stored by FindBestTarget)
};
static_assert(offsetof(CDAC_Ability_SandKing_BurrowStrike, m_vecDistanceCells) == 0x538,
              "CDAC_Ability_SandKing_BurrowStrike::m_vecDistanceCells offset");
static_assert(offsetof(CDAC_Ability_SandKing_BurrowStrike, m_pBestTarget) == 0x5c8,
              "CDAC_Ability_SandKing_BurrowStrike::m_pBestTarget offset");

// src: guess - find the farthest enemy within distance_cells and cache it in m_pBestTarget.
void* CDAC_Ability_SandKing_BurrowStrike::FindBestTarget()
{
    int32_t nRange = GetLevelSpecialValue(m_vecDistanceCells, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRange,
        2,
        0x37,
        0,
        FIND_FARTHEST);
    if (vecUnits.Count() == 0)
        return nullptr;
    m_pBestTarget = vecUnits[0];
    return vecUnits[0];
}
