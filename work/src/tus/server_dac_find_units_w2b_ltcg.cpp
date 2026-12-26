// src: RTTI CDAC_Ability_Storm_Spirit_Ball_Lightning (0x15df50),
//      CDAC_Ability_EmberSpirit_SleightOfFist (0x15f9b0), CDAC_Ability_Legion_Commander_Duel (0x13ebb0);
//      sibling LTCG callers CDAC_Ability_Jull_Beeftron, CDAC_Ability_SpiritBreaker_ChargeOfDarkness,
//      CDAC_Modifier_JullPassive;
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0),
//      "damage", "damage_per_cell", "speed", "width", "distance_cells",
//      "bonus_damage", "cells", "attack_interval", "armor_per_enemy".
// Authentic /GL LTCG unit-search caller group (server.dll 0x110000..0x220000, game recipe 14.29.30148 valve
// /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include).

#include <limits.h>
#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "source2/server_dac_ability_cast.h"
#include "source2/dac_pathfinder.h"
#include "../server.dll/include/dac_board_grid.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);      // src: server.dll:0x0b49a0
CDAC_NPC* GetAbilityCasterOutOfLine(const CDAC_Ability* pAbility); // src: server.dll:0x0cc320

static inline const Vector& EntityAbsOrigin(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

static inline Vector CopyEntityAbsOrigin(const CBaseEntity* pEntity)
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

// ---- Sibling server.dll callers keeping FindUnitsInCellRange parameters live under /GL ----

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

// ---- CDAC_Ability_Storm_Spirit_Ball_Lightning (server.dll:0x15df50, 825 B, vtable slot 219) ----
class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    int32_t m_nProjectileID;              // +0x538 (schema)
    Vector m_vProjectileLocation;         // +0x53c (schema)
    CHandle<CDAC_NPC> m_hHitHero;         // +0x548 (schema)
    CDAC_PathfindingCell* m_pTargetCell;  // +0x550
    CUtlVector<int32_t> m_vecSpeed;       // +0x558 ("speed")
    CUtlVector<int32_t> m_vecWidth;       // +0x570 ("width")
    CUtlVector<int32_t> m_vecDamage;      // +0x588 ("damage")
    CUtlVector<int32_t> m_vecDamagePerCell; // +0x5a0 ("damage_per_cell")
    CUtlVector<int32_t> m_vecDistanceCells; // +0x5b8 ("distance_cells")
};
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_vecDistanceCells) == 0x5b8,
              "CDAC_Ability_Storm_Spirit_Ball_Lightning::m_vecDistanceCells offset");

// src: guess - find an open unreserved cell adjacent to the farthest enemy within distance_cells.
Vector CDAC_Ability_Storm_Spirit_Ball_Lightning::GetCastTargetPosition()
{
    int32_t nDistanceCells = GetLevelSpecialValue(m_vecDistanceCells, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nDistanceCells,
        2,
        0x37,
        0,
        FIND_FARTHEST);

    for (CDAC_NPC* pUnit : vecUnits) {
        DACCellSearchOptions_t options;
        options.m_vecSortOrigin = CopyEntityAbsOrigin(GetAbilityCasterOutOfLine(this));
        options.m_pIgnoreUnit = nullptr;
        options.m_nFlags = 0;
        const CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(EntityAbsOrigin(pUnit), 1, options);
        if (pCell && !pCell->m_bReserved)
            return BoardPositionToWorld(pCell->m_Position);
    }

    return vec3_invalid;
}

// ---- CDAC_Ability_EmberSpirit_SleightOfFist (server.dll:0x15f9b0, 569 B, vtable slot 236) ----
class CDAC_Ability_EmberSpirit_SleightOfFist : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    int32_t m_nFXMarkerIndex;               // +0x538 (schema)
    CBaseHandle m_hHitHero;                 // +0x53c (schema)
    CUtlVector<int32_t> m_vecBonusDamage;   // +0x540 ("bonus_damage")
    CUtlVector<int32_t> m_vecCells;         // +0x558 ("cells")
    CUtlVector<float> m_vecAttackInterval;  // +0x570 ("attack_interval")
};
static_assert(offsetof(CDAC_Ability_EmberSpirit_SleightOfFist, m_vecCells) == 0x558,
              "CDAC_Ability_EmberSpirit_SleightOfFist::m_vecCells offset");

// src: guess - reject rooted casters and require an enemy within cells range.
bool CDAC_Ability_EmberSpirit_SleightOfFist::CheckCastCondition()
{
    if (HasModifierState(GetAbilityCaster(this), MODIFIER_STATE_ROOTED))
        return false;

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

// ---- CDAC_Ability_Legion_Commander_Duel (server.dll:0x13ebb0, 439 B, vtable slot 218) ----
class CDAC_Ability_Legion_Commander_Duel : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

// src: guess - select the lowest-health castable enemy within 1 cell of the caster.
void* CDAC_Ability_Legion_Commander_Duel::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0x400000,
        FIND_ANY_ORDER);

    CDAC_NPC* pBest = nullptr;
    int32_t nLowestHealth = INT_MAX;
    for (CDAC_NPC* pUnit : vecUnits) {
        if (CanCastOnTarget(pUnit) && pUnit->m_iHealth < nLowestHealth) {
            pBest = pUnit;
            nLowestHealth = pUnit->m_iHealth;
        }
    }
    return pBest;
}
