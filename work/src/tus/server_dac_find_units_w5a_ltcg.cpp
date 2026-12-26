// src: RTTI CDAC_Ability_Legion_Commander_Duel (0x13ebb0), CDAC_Ability_EmberSpirit_SleightOfFist (0x15f9b0),
//      CDAC_Ability_Morphling_Waveform (0x0e24e0), CDAC_Ability_Storm_Spirit_Ball_Lightning (0x15df50),
//      CDAC_Ability_Spectre_SpectralDagger (0x309d10), CDAC_Ability_Meepo_Poof (0x2fe2d0),
//      CDAC_Modifier_Tiny_Toss (0x0e4a90), CDAC_Modifier_Anessix_HellInACell (0x361a50);
//      anchor callers CDAC_Ability_Jull_Beeftron, CDAC_Modifier_JullPassive;
//      str "FindUnitsInCellRange" (0x0cb2d0), "SortUnitsVectorByFindRules" (0x0caba0),
//      "modifier_tiny_toss_stundamage", "modifier_stunned", "duration", "damage", "damage_radius".
// Authentic /GL LTCG unit-search caller group (Wave 5A, game recipe 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics-
// /fp:fast /volatileMetadata- /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src):
// Reuses the real FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules bodies and minimal anchor callers
// so MSVC whole-program analysis keeps all FindUnitsInCellRange parameters live while proving each caller's local
// CUtlVector<CDAC_NPC*> does not escape; defining the out-of-line modifier caster helper (server.dll:0x0f2940) in
// the same LTCG link lets MSVC IPRA preserve r10 across the call in Tiny_Toss and Anessix_HellInACell.

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_board_grid.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_ability_cast.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
CDAC_NPC* GetAbilityCasterOutOfLine(CDAC_Ability* pAbility);  // src: guess - server.dll:0x0cc320

static inline const Vector& EntityAbsOrigin(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

static inline Vector EntityAbsOriginVal(const CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

static inline DACBoardPosition_t ToBoardPosition(DACBoardCell_t cell)
{
    DACBoardPosition_t pos;
    pos.x = cell.m_nRow;
    pos.y = cell.m_nColumn;
    return pos;
}

static inline bool IsWorldPosCellFree(Vector vecPos)
{
    if (!(vecPos == vec3_invalid)) {
        CDAC_PathfindingCell* pCell = g_DACPathfinder.GetCell(ToBoardPosition(WorldToBoardCell(vecPos)));
        if (pCell)
            return !pCell->m_bReserved;
    }
    return false;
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

// src: server.dll:0x0f2940 (out-of-line CDAC_Modifier::GetCaster leaf, 93 B); LTCG IPRA preserves r10 across call
CDAC_NPC* GetModifierCasterOutOfLine(CDAC_Modifier* pMod)
{
    return ToDACNPC(EntityFromHandle(pMod->m_hCaster));
}

// ---- Minimal LTCG parameter-variance anchor callers (not re-harvested here) ----
class CDAC_Ability_Jull_Beeftron : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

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

class CDAC_Modifier_JullPassive : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    float m_flTickAmount;
    float m_flHypePerSurroundingUnit;
    float m_flTalentCritProc;
    int32_t m_nArmorPerEnemy;
};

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

// ---- 1. CDAC_Ability_Legion_Commander_Duel::FindBestTarget (server.dll:0x13ebb0, 541 B, 5ch) ----
class CDAC_Ability_Legion_Commander_Duel : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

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
    int32_t nLowestHP = 0x7fffffff;
    for (CDAC_NPC* pUnit : vecUnits) {
        if (CanCastOnTarget(pUnit) && pUnit->m_iHealth < nLowestHP) {
            pBest = pUnit;
            nLowestHP = pUnit->m_iHealth;
        }
    }
    return pBest;
}

// ---- 2. CDAC_Ability_EmberSpirit_SleightOfFist::CheckCastCondition (server.dll:0x15f9b0, 569 B, 3ch) ----
class CDAC_Ability_EmberSpirit_SleightOfFist : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    int32_t m_nFXMarkerIndex;                      // +0x538
    CHandle<CBaseEntity> m_hHitHero;               // +0x53c
    CUtlVector<int32_t> m_vecDamage;               // +0x540
    CUtlVector<int32_t> m_vecRadius;               // +0x558
    CUtlVector<float> m_vecAttackInterval;         // +0x570
    CUtlVector<CHandle<CBaseEntity>> m_vecTargets; // +0x588
    Vector m_vCastLoc;                             // +0x5a0
};
static_assert(offsetof(CDAC_Ability_EmberSpirit_SleightOfFist, m_vecRadius) == 0x558, "SleightOfFist::m_vecRadius");
static_assert(offsetof(CDAC_Ability_EmberSpirit_SleightOfFist, m_vecTargets) == 0x588, "SleightOfFist::m_vecTargets");

bool CDAC_Ability_EmberSpirit_SleightOfFist::CheckCastCondition()
{
    if (HasModifierState(GetAbilityCaster(this), MODIFIER_STATE_ROOTED))
        return false;

    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        2,
        0x37,
        0x400000,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- 3. CDAC_Ability_Morphling_Waveform::GetCastTargetPosition (server.dll:0x0e24e0, 825 B) ----
class CDAC_Ability_Morphling_Waveform : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    CUtlVector<int32_t> m_vecField538; // +0x538 guess: ability KV vector
    CUtlVector<int32_t> m_vecField550; // +0x550 guess: ability KV vector
    CUtlVector<int32_t> m_vecField568; // +0x568 guess: ability KV vector
    CUtlVector<int32_t> m_vecField580; // +0x580 guess: ability KV vector
    CUtlVector<int32_t> m_vecRange;    // +0x598
};
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_vecRange) == 0x598, "Morphling_Waveform::m_vecRange");

Vector CDAC_Ability_Morphling_Waveform::GetCastTargetPosition()
{
    int32_t nRange = GetLevelSpecialValue(m_vecRange, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRange,
        2,
        0x37,
        0,
        FIND_FARTHEST);

    for (CDAC_NPC* pUnit : vecUnits) {
        DACCellSearchOptions_t options;
        options.m_vecSortOrigin = EntityAbsOriginVal(GetAbilityCasterOutOfLine(this));
        options.m_pIgnoreUnit = nullptr;
        options.m_nFlags = 0;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(EntityAbsOriginVal(pUnit), 1, options);
        if (pCell && !pCell->m_bReserved)
            return BoardPositionToWorld(pCell->m_Position);
    }
    return vec3_invalid;
}

// ---- 4. CDAC_Ability_Storm_Spirit_Ball_Lightning::GetCastTargetPosition (server.dll:0x15df50, 825 B) ----
class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    uint64_t m_aPrefix[0x80 / 8];   // +0x538..+0x5b8 // RULE-EXCEPTION: filler-member, unread ability KV vectors before m_vecRange
    CUtlVector<int32_t> m_vecRange; // +0x5b8
};
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_vecRange) == 0x5b8, "Ball_Lightning::m_vecRange");

Vector CDAC_Ability_Storm_Spirit_Ball_Lightning::GetCastTargetPosition()
{
    int32_t nRange = GetLevelSpecialValue(m_vecRange, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRange,
        2,
        0x37,
        0,
        FIND_FARTHEST);

    for (CDAC_NPC* pUnit : vecUnits) {
        DACCellSearchOptions_t options;
        options.m_vecSortOrigin = EntityAbsOriginVal(GetAbilityCasterOutOfLine(this));
        options.m_pIgnoreUnit = nullptr;
        options.m_nFlags = 0;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(EntityAbsOriginVal(pUnit), 1, options);
        if (pCell && !pCell->m_bReserved)
            return BoardPositionToWorld(pCell->m_Position);
    }
    return vec3_invalid;
}

// ---- 5. CDAC_Ability_Spectre_SpectralDagger::FindBestTarget (server.dll:0x309d10, 842 B, 4ch) ----
class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

void* CDAC_Ability_Spectre_SpectralDagger::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        8,
        2,
        0x37,
        0x10,
        FIND_FARTHEST);

    for (CDAC_NPC* pUnit : vecUnits) {
        if (EntityFromHandle(pUnit->m_hSummonOwner) && !pUnit->m_bSpecialSummon)
            continue;

        DACCellSearchOptions_t options;
        options.m_vecSortOrigin = EntityAbsOriginVal(GetAbilityCasterOutOfLine(this));
        options.m_pIgnoreUnit = nullptr;
        options.m_nFlags = 0;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(EntityAbsOriginVal(pUnit), 1, options);
        if (pCell && !pCell->m_bReserved)
            return pUnit;
    }
    return nullptr;
}

// ---- 6. CDAC_Ability_Meepo_Poof::CheckCastCondition (server.dll:0x2fe2d0, 1,125 B) ----
class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    Vector GetCastPosition() const { return m_vCastPosition; }

    CUtlVector<int32_t> m_vecDamage; // +0x538 ("damage")
    CUtlVector<int32_t> m_vecRadius; // +0x550 ("radius")
    int32_t m_nFXIndex;              // +0x568
};
static_assert(offsetof(CDAC_Ability_Meepo_Poof, m_vecRadius) == 0x550, "CDAC_Ability_Meepo_Poof::m_vecRadius");
static_assert(sizeof(CDAC_Ability_Meepo_Poof) == 0x570, "CDAC_Ability_Meepo_Poof size");

bool CDAC_Ability_Meepo_Poof::CheckCastCondition()
{
    return (IsWorldPosCellFree(GetCastPosition()) ||
            EntityFromHandle(g_DACPathfinder.GetCell(ToBoardPosition(WorldToBoardCell(GetCastPosition())))->m_hUnit) == GetAbilityCaster(this))
        && FindUnitsInCellRange(
            GetAbilityCaster(this)->m_iTeamNum,
            GetCastPosition(),
            GetLevelSpecialValue(m_vecRadius, m_iLevel),
            2,
            0x37,
            0xc00000,
            FIND_ANY_ORDER).Count() != 0;
}

// ---- 7. CDAC_Modifier_Tiny_Toss::OnTossLanded (server.dll:0x0e4a90, 772 B, 5ch) ----
class CDAC_Modifier_Tiny_Toss : public CDAC_Modifier {
public:
    virtual void OnTossLanded();

    uint64_t m_aTossData[0x40 / 8]; // +0x840..+0x880 // RULE-EXCEPTION: filler-member, unread toss trajectory state before damage fields
    int32_t m_nDamage;              // +0x880
    int32_t m_nDamageRadius;        // +0x884
    float m_flStunDuration;         // +0x888
};
static_assert(offsetof(CDAC_Modifier_Tiny_Toss, m_nDamage) == 0x880, "Tiny_Toss::m_nDamage");

void CDAC_Modifier_Tiny_Toss::OnTossLanded()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        m_iTeam,
        EntityAbsOrigin(GetModifierParent(this)),
        m_nDamageRadius,
        2,
        0x37,
        0x4000000,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        KeyValues kv("modifier_tiny_toss_stundamage");
        kv.SetFloat("duration", m_flStunDuration);
        kv.SetInt("damage", m_nDamage);
        kv.SetInt("damage_radius", m_nDamageRadius);
        CDAC_Ability* pAbility = GetModifierAbility(this);
        pUnit->AddNewModifier(GetModifierCasterOutOfLine(this), pAbility, "modifier_tiny_toss_stundamage", &kv, false);
    }
}

// ---- 8. CDAC_Modifier_Anessix_HellInACell::OnIntervalThink (server.dll:0x361a50, 820 B, 5ch) ----
class CDAC_Modifier_Anessix_HellInACell : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    float m_flStunDuration; // +0x840
    int32_t m_nRadius;      // +0x844
};
static_assert(offsetof(CDAC_Modifier_Anessix_HellInACell, m_nRadius) == 0x844, "HellInACell::m_nRadius");

void CDAC_Modifier_Anessix_HellInACell::OnIntervalThink()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierParent(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierParent(this)),
        m_nRadius,
        2,
        0x37,
        0x4000000,
        FIND_ANY_ORDER);

    KeyValues kv("modifier_stunned");
    kv.SetFloat("duration", m_flStunDuration);
    for (CDAC_NPC* pUnit : vecUnits) {
        CDAC_Ability* pAbility = GetModifierAbility(this);
        pUnit->AddNewModifier(GetModifierCasterOutOfLine(this), pAbility, "modifier_stunned", &kv, false);
    }
    FUN_2a2d00(this, false);
}
