// src: RTTI CDAC_Ability_VengefulSpirit_WaveOfTerror (0x2f4880), CDAC_Ability_Jull_Beeftron (0x3966e0),
//      CDAC_Ability_SpiritBreaker_ChargeOfDarkness (0x2f9620), CDAC_Modifier_JullPassive (0x395550),
//      CDAC_Ability_DeathProphet_Exorcism (0x2f6240), CDAC_Ability_Pangolier_ShieldCrash (0x307d10),
//      CDAC_Ability_Enno_AirBrawl (0x385dd0), CDAC_Modifier_Synergy_Swordsman (0x34b850),
//      CDAC_Ability_WraithKing_WraithfireBlast (0x301d50);
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0), "armor_per_enemy".
// Authentic /GL LTCG unit-search caller group (game code, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast):
// Including the real FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules bodies lets MSVC whole-program
// escape analysis prove that the returned CUtlVector<CDAC_NPC*> never escapes, dropping dead stores in each caller's
// inline ~CUtlVector while varied caller arguments keep all FindUnitsInCellRange parameters live.

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/i2_dac_modifier_synergy.h"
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

// ---- CDAC_Ability_VengefulSpirit_WaveOfTerror (server.dll:0x2f4880, 660 B, vtable slot 218) ----
class CDAC_Ability_VengefulSpirit_WaveOfTerror : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    CUtlVector<int32_t> m_vecProjectileDamage; // +0x538
    CUtlVector<float> m_vecDuration;           // +0x550
    CUtlVector<int32_t> m_vecArmorLoss;        // +0x568
    CUtlVector<int32_t> m_vecAbilityRange;     // +0x580
};
static_assert(offsetof(CDAC_Ability_VengefulSpirit_WaveOfTerror, m_vecAbilityRange) == 0x580,
              "WaveOfTerror::m_vecAbilityRange offset");

// src: guess - find enemies within ability_range cells, preferring caster's current enemy if castable and in range.
void* CDAC_Ability_VengefulSpirit_WaveOfTerror::FindBestTarget()
{
    int32_t nRange = GetLevelSpecialValue(m_vecAbilityRange, m_iLevel);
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

// ---- CDAC_Ability_Jull_Beeftron (server.dll:0x3966e0, 414 B, vtable slot 236) ----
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

// ---- CDAC_Ability_SpiritBreaker_ChargeOfDarkness (server.dll:0x2f9620, 418 B, vtable slot 218) ----
class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

// src: guess - find the farthest enemy within 8 cells (with flag 0x400000).
void* CDAC_Ability_SpiritBreaker_ChargeOfDarkness::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        8,
        2,
        0x37,
        0x400000,
        FIND_FARTHEST);

    if (vecUnits.Count() == 0)
        return nullptr;
    return vecUnits[0];
}

// ---- CDAC_Modifier_JullPassive (server.dll:0x395550, 543 B) ----
class CDAC_Modifier_JullPassive : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    float m_flTickAmount;             // +0x840 ("tick_amount")
    float m_flHypePerSurroundingUnit; // +0x844 ("hype_per_surrounding_unit")
    float m_flTalentCritProc;         // +0x848
    int32_t m_nArmorPerEnemy;         // +0x84c ("armor_per_enemy")
};
static_assert(offsetof(CDAC_Modifier_JullPassive, m_nArmorPerEnemy) == 0x84c,
              "CDAC_Modifier_JullPassive::m_nArmorPerEnemy offset");

// src: guess - grant armor per surrounding unit within 1 cell of the parent, excluding the caster itself.
CModifierFunctionResult CDAC_Modifier_JullPassive::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    (void)params;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierParent(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierParent(this)),
        1,
        3,
        0x37,
        0,
        FIND_ANY_ORDER);

    vecUnits.FindAndFastRemove(GetModifierCaster(this));
    return CModifierFunctionResult(static_cast<float>(vecUnits.Count() * m_nArmorPerEnemy));
}

// ---- CDAC_Ability_DeathProphet_Exorcism (server.dll:0x2f6240, 282 B, vtable slot 236) ----
class CDAC_Ability_DeathProphet_Exorcism : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<int32_t> m_vecRadius; // +0x538 ("radius")
};
static_assert(offsetof(CDAC_Ability_DeathProphet_Exorcism, m_vecRadius) == 0x538,
              "CDAC_Ability_DeathProphet_Exorcism::m_vecRadius offset");

// src: guess - castable when at least one enemy is within radius cells of the parent unit.
bool CDAC_Ability_DeathProphet_Exorcism::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityParentEntity(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityParentEntity(this)),
        nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_Pangolier_ShieldCrash (server.dll:0x307d10, 282 B, vtable slot 236) ----
class CDAC_Ability_Pangolier_ShieldCrash : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<float> m_vecBuffDuration;     // +0x538 ("duration")
    CUtlVector<float> m_vecJumpDuration;     // +0x550 ("jump_duration")
    CUtlVector<int32_t> m_vecJumpHeight;     // +0x568 ("jump_height")
    CUtlVector<int32_t> m_vecDamage;         // +0x580 ("damage")
    CUtlVector<int32_t> m_vecDamageReduction;// +0x598 ("damage_reduction")
    CUtlVector<int32_t> m_vecRadius;         // +0x5b0 ("radius")
};
static_assert(offsetof(CDAC_Ability_Pangolier_ShieldCrash, m_vecRadius) == 0x5b0,
              "CDAC_Ability_Pangolier_ShieldCrash::m_vecRadius offset");

// src: guess - castable when at least one enemy is within radius cells of the parent unit.
bool CDAC_Ability_Pangolier_ShieldCrash::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityParentEntity(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityParentEntity(this)),
        nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_Enno_AirBrawl (server.dll:0x385dd0, 316 B, vtable slot 236) ----
class CDAC_Ability_Enno_AirBrawl : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    uint64_t nSearchFlags; // +0x538 (src: schema CDAC_Ability_Enno_AirBrawl::nSearchFlags)
};
static_assert(offsetof(CDAC_Ability_Enno_AirBrawl, nSearchFlags) == 0x538,
              "CDAC_Ability_Enno_AirBrawl::nSearchFlags offset");

// src: guess - castable when at least one enemy matching nSearchFlags is within 8 cells of the parent unit.
bool CDAC_Ability_Enno_AirBrawl::CheckCastCondition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityParentEntity(this)),
        8,
        2,
        0x37,
        static_cast<int32_t>(nSearchFlags),
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Modifier_Synergy_Swordsman (server.dll:0x34b850, 348 B, vtable slot 67) ----
class CDAC_Modifier_Synergy_Swordsman : public CDAC_Modifier_Synergy {
public:
    void OnIntervalThink() override;

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct"
    int32_t m_nUnitsInRange;                 // +0x868 guess: adjacent enemies count
};
static_assert(offsetof(CDAC_Modifier_Synergy_Swordsman, m_nUnitsInRange) == 0x868,
              "CDAC_Modifier_Synergy_Swordsman::m_nUnitsInRange offset");

// src: guess - count enemies within 1 cell of the parent unit on each interval think.
void CDAC_Modifier_Synergy_Swordsman::OnIntervalThink()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierParent(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierParent(this)),
        1,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    m_nUnitsInRange = vecUnits.Count();
}

// src: guess - move-assignment swap helper for CUtlVector (matches Source 2 CUtlMemory::Swap + CUtlVector::Swap)
template <class T>
static inline void MoveAssignUtlVector(CUtlVector<T>& dst, CUtlVector<T>&& src)
{
    if (&dst != &src) {
        V_swap(dst.m_Memory.m_nGrowSize, src.m_Memory.m_nGrowSize);
        V_swap(dst.m_Memory.m_pMemory, src.m_Memory.m_pMemory);
        V_swap(dst.m_Memory.m_nAllocationCount, src.m_Memory.m_nAllocationCount);
        V_swap(dst.m_Size, src.m_Size);
    }
}

// ---- CDAC_Ability_WraithKing_WraithfireBlast (server.dll:0x301d50, 1,137 B, vtable slot 218) ----
class CDAC_Ability_WraithKing_WraithfireBlast : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    int32_t m_nFXIndex;                    // +0x538 (src: schema m_nFXIndex)
    CUtlVector<float> m_vecStunDuration;   // +0x540 (src: str "stun_duration")
    CUtlVector<float> m_vecDamageDuration; // +0x558 (src: str "damage_duration")
    CUtlVector<float> m_vecTickInterval;   // +0x570 (src: str "tick_interval")
    CUtlVector<int32_t> m_vecDamage;       // +0x588 (src: str "damage")
    CUtlVector<int32_t> m_vecProjSpeed;    // +0x5a0 (src: str "projectile_speed")
    CUtlVector<int32_t> m_vecRange;        // +0x5b8 (src: str "range")
    CUtlVector<int32_t> m_vecFallbackRange;// +0x5d0 (src: str "fallback_range")
};
static_assert(offsetof(CDAC_Ability_WraithKing_WraithfireBlast, m_vecRange) == 0x5b8,
              "WraithfireBlast::m_vecRange offset");
static_assert(offsetof(CDAC_Ability_WraithKing_WraithfireBlast, m_vecFallbackRange) == 0x5d0,
              "WraithfireBlast::m_vecFallbackRange offset");

// src: guess - prefer non-summon (or special-summon) enemies within range; else any enemy within fallback_range.
void* CDAC_Ability_WraithKing_WraithfireBlast::FindBestTarget()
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

    for (int i = 0; i < vecUnits.Count(); ++i) {
        CDAC_NPC* pUnit = vecUnits[i];
        if (!EntityFromHandle(pUnit->m_hSummonOwner) || pUnit->m_bSpecialSummon)
            return pUnit;
    }

    int32_t nFallbackRange = GetLevelSpecialValue(m_vecFallbackRange, m_iLevel);
    MoveAssignUtlVector(
        vecUnits,
        FindUnitsInCellRange(
            GetAbilityCaster(this)->m_iTeamNum,
            EntityAbsOrigin(GetAbilityCaster(this)),
            nFallbackRange,
            2,
            0x37,
            0,
            FIND_ANY_ORDER));

    if (vecUnits.Count() == 0)
        return nullptr;
    return vecUnits[0];
}
