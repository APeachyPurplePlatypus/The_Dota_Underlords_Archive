// src: RTTI CDAC_Modifier_QueenofPain_3star (0x179c30),
//      CDAC_Ability_Luna_Eclipse (0x173ea0), CDAC_Modifier_Hobgen_Firebomb (0x1500d0);
//      sibling LTCG callers CDAC_Ability_Jull_Beeftron, CDAC_Ability_SpiritBreaker_ChargeOfDarkness,
//      CDAC_Modifier_JullPassive;
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0),
//      "evasion", "radius", "beams", "hit_count", "beam_damage", "beam_stun", "beam_interval",
//      "modifier_on_fire", "duration", "team", "damage", "fire_duration", "position".
// Authentic /GL LTCG unit-search caller group (server.dll 0x110000..0x220000, game recipe 14.29.30148 valve
// /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include).

#include <limits.h>
#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "../server.dll/include/dac_board_grid.h"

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

// ---- Minimal anchor callers keeping FindUnitsInCellRange parameters live under /GL ----

class CDAC_Ability_Jull_Beeftron : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// src: guess - castable when at least one enemy is within 1 cell of the caster (varies nTypeFilter=0).
bool CDAC_Ability_Jull_Beeftron::CheckCastCondition()
{
    return FindUnitsInCellRange(
               GetAbilityCaster(this)->m_iTeamNum,
               EntityAbsOrigin(GetAbilityCaster(this)),
               1,
               2,
               0,
               0,
               FIND_ANY_ORDER)
               .Count() != 0;
}

class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

// src: guess - find the farthest enemy within 8 cells (varies nOrder=FIND_FARTHEST).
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

// src: guess - grant armor per surrounding unit within 1 cell of caster (varies nTeamFilter=3).
CModifierFunctionResult CDAC_Modifier_JullPassive::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    (void)params;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierCaster(this)),
        1,
        3,
        0x37,
        0,
        FIND_ANY_ORDER);

    vecUnits.FindAndFastRemove(GetModifierParent(this));
    return CModifierFunctionResult(static_cast<float>(vecUnits.Count() * m_nArmorPerEnemy));
}

// ---- CDAC_Modifier_QueenofPain_3star (server.dll:0x179c30, 648 B, 5 chunks) ----
class CDAC_Modifier_QueenofPain_3star : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);

    int32_t m_nEvasion; // +0x840 ("evasion")
    int32_t m_nRadius;  // +0x844 ("radius")
};
static_assert(offsetof(CDAC_Modifier_QueenofPain_3star, m_nRadius) == 0x844,
              "CDAC_Modifier_QueenofPain_3star::m_nRadius offset");

// src: guess - grant evasion against attackers within m_nRadius cells of caster.
CModifierFunctionResult CDAC_Modifier_QueenofPain_3star::GetModifierEvasion_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;

    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierCaster(this)),
        m_nRadius,
        2,
        0x37,
        0x4000010,
        FIND_ANY_ORDER);

    if (UtlVectorFind(vecUnits, pAttacker) >= 0)
        return static_cast<float>(m_nEvasion);
    return 0.0f;
}

// ---- CDAC_Ability_Luna_Eclipse (server.dll:0x173ea0, 1,106 B, 4 chunks, vtable slot 236) ----
class CDAC_Ability_Luna_Eclipse : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<int32_t> m_vecRadius;     // +0x538 ("radius")
    CUtlVector<int32_t> m_vecBeams;      // +0x550 ("beams")
    CUtlVector<int32_t> m_vecHitCount;   // +0x568 ("hit_count")
    CUtlVector<int32_t> m_vecBeamDamage; // +0x580 ("beam_damage")
    CUtlVector<float> m_vecBeamStun;     // +0x598 ("beam_stun")
    CUtlVector<float> m_vecBeamInterval; // +0x5b0 ("beam_interval")
};
static_assert(offsetof(CDAC_Ability_Luna_Eclipse, m_vecBeamDamage) == 0x580,
              "CDAC_Ability_Luna_Eclipse::m_vecBeamDamage offset");

// src: guess - 3-star Eclipse casts when >=2 enemies in range, 1 enemy with HP > 1.5x beam_damage, or all enemies are in range.
bool CDAC_Ability_Luna_Eclipse::CheckCastCondition()
{
    if (!g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled() || GetAbilityCaster(this)->m_nRank != 3)
        return false;

    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecInRange = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);

    CUtlVector<CDAC_NPC*> vecAll = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        8,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);

    if (vecInRange.Count() > 1)
        return true;

    if (vecInRange.Count() > 0) {
        int32_t nBeamDamage = GetLevelSpecialValue(m_vecBeamDamage, m_iLevel);
        if (static_cast<float>(vecInRange[0]->m_iHealth) > static_cast<float>(nBeamDamage) * 1.5f)
            return true;
    }

    if (vecAll.Count() == vecInRange.Count())
        return true;

    return false;
}

// src: server.dll:0x2a4660 (86 B leaf) - out-of-line parent lookup (preserves r10 and xmm regs under /GL)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

// ---- CDAC_Modifier_Hobgen_Firebomb (server.dll:0x1500d0, 708 B, 5 chunks, vtable slot 67) ----
class CDAC_Modifier_Hobgen_Firebomb : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nDamage;      // +0x840 ("damage")
    int32_t m_nRadius;      // +0x844 ("radius")
    float m_flFireDuration; // +0x848 ("fire_duration")
    Vector m_vPosition;     // +0x84c ("position")
};
static_assert(offsetof(CDAC_Modifier_Hobgen_Firebomb, m_vPosition) == 0x84c,
              "CDAC_Modifier_Hobgen_Firebomb::m_vPosition offset");

// src: guess - ignite and damage all enemies in radius around firebomb impact, then destroy thinker.
void CDAC_Modifier_Hobgen_Firebomb::OnIntervalThink()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        m_iTeam,
        m_vPosition,
        m_nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        KeyValues kv("modifier_on_fire");
        kv.SetFloat("duration", m_flFireDuration);
        kv.SetInt("team", GetParent()->m_iTeamNum);
        pUnit->AddNewModifier(GetParent(), nullptr, "modifier_on_fire", &kv, false);
        FUN_2b65f0(GetParent(), pUnit, GetModifierAbility(this), static_cast<float>(m_nDamage), DAMAGE_TYPE_MAGICAL, 0, 0);
    }

    FUN_2a2d00(this, false);
}
