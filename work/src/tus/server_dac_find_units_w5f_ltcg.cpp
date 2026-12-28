// src: RTTI CDAC_Ability_Omniknight_Purification (0x118a80), CDAC_Ability_Dazzle_ShadowWave (0x15ab10),
//      CDAC_Ability_Tiny_Toss (0x0e39b0), CDAC_NaturesProphet_Summon (0x11e7a0),
//      CDAC_Modifier_CrystalMaiden_BrillianceAura (0x12abd0), CDAC_Ability_Puck_IllusoryOrb (0x0edd50),
//      CDAC_Ability_Lich_FrostShield (0x306190), CDAC_Ability_Meepo_Poof (0x2fdac0);
//      str "particles/units/heroes/hero_crystalmaiden/cm_brilliance_aura.vpcf", ".../cm_brilliance_aura_target.vpcf".
// /GL group of the FindUnits callers (game recipe 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include
// /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src). Every caller in the group is a function of server.dll and has its bytes in this link,
// also Jull_Beeftron 0x3966e0, SpiritBreaker_ChargeOfDarkness 0x2f9620 and JullPassive 0x395550 (recorded from
// server_dac_find_units_in_cell_range_callers_ltcg.cpp). Callees: UnitFilter 0x0ca640, FindUnits 0x0cae00, FindUnitsInCellRange 0x0cb2d0,
// FUN_1f5360, SortUnitsVectorByFindRules 0x0caba0, the GetCaster leaf 0x0cc320.

#define GAME_DLL
#include <stdlib.h>

#include "../server.dll/0x0ca640_UnitFilter.cpp"
#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_board_grid.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/dac_modifier_minimum.h"
#include "../server.dll/include/h1_dac_modifier_helpers.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_item_dtors.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/server_dac_ability_lich_frost_shield.h"
#include "source2/tier1/utlstringbuilder.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
void FUN_2b4580(CDAC_NPC* pUnit, float flMana);               // src: guess - server.dll:0x2b4580

// server.dll:0x3a4080 (22 B, a leaf without .pdata, so it cannot have a row). src: public SDK CBaseEntity::GetMoveParent
// It stays a call in the loops of 0xedd50 and 0x306190 and is expanded behind three tests.
CBaseEntity* FUN_3a4080(const CBaseEntity* pEntity)
{
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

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

static inline bool IsRegularSummon(const CDAC_NPC* pUnit)
{
    return EntityFromHandle(pUnit->m_hSummonOwner) != nullptr && !pUnit->m_bSpecialSummon;
}

static inline float GetModifierMaximumRange(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;

    float flMaximum = 0.0f;
    for (ModifierFunctionHandler_t& handler : *pHandlers) {
        CModifierFunctionResult result = (handler.m_pModifier->*handler.m_pfnHandler)(params);
        flMaximum = Max(result.m_flValue, flMaximum);
    }
    return flMaximum;
}

static inline float GetModifierMaximumPtr(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;

    float flMaximum = 0.0f;
    ModifierFunctionHandler_t* pCur = pHandlers->Base();
    ModifierFunctionHandler_t* pEnd = pCur + pHandlers->Count();
    for (; pCur != pEnd; ++pCur) {
        CModifierFunctionResult result = (pCur->m_pModifier->*pCur->m_pfnHandler)(params);
        flMaximum = Max(result.m_flValue, flMaximum);
    }
    return flMaximum;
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

// src: server.dll:0x0cae00 (verbatim; /GL eliminates dead nTypeFilter r9d)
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

// src: server.dll:0x0cc320 (out-of-line CDAC_Ability::GetCaster leaf)
CDAC_NPC* GetAbilityCasterOutOfLine(const CDAC_Ability* pAbility)
{
    return ToDACNPC(GameEntityFromHandle(pAbility->m_hOwnerEntity));
}

// ---- 1. CDAC_Ability_Omniknight_Purification::FindBestTarget (server.dll:0x118a80, 939 B, 5 chunks) ----
class CDAC_Ability_Omniknight_Purification : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

void* CDAC_Ability_Omniknight_Purification::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecAllies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum,
        1,
        0x37,
        0,
        vec3_invalid,
        FIND_ANY_ORDER);
    if (vecAllies.Count() == 0)
        return nullptr;

    bool bAllowSummon = IsRegularSummon(vecAllies[0]);
    int nLowestPct = 100;
    CDAC_NPC* pBest = nullptr;
    for (CDAC_NPC* pUnit : vecAllies) {
        if (GetModifierMaximumPtr(pUnit->m_pModifierManager, MODIFIER_PROPERTY_DISABLE_HEALING, g_DefaultModifierParams) == 1.0f)
            continue;
        if (pUnit->m_bIsPlaceableItem)
            continue;
        if (GetHealthPercent(pUnit) >= nLowestPct)
            continue;
        if (!bAllowSummon && IsRegularSummon(pUnit))
            continue;
        nLowestPct = GetHealthPercent(pUnit);
        pBest = pUnit;
    }
    return pBest;
}

// ---- 2. CDAC_Ability_Dazzle_ShadowWave::FindBestTarget (server.dll:0x15ab10, 1,104 B, 7 chunks) ----
class CDAC_Ability_Dazzle_ShadowWave : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

void* CDAC_Ability_Dazzle_ShadowWave::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecAllies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum,
        1,
        0x37,
        0x1000,
        vec3_invalid,
        FIND_ANY_ORDER);
    if (vecAllies.Count() == 0)
        return nullptr;

    bool bAllowSummon = IsRegularSummon(vecAllies[0]);
    CDAC_NPC* pBest = nullptr;
    int nLowestPct = 100;
    for (CDAC_NPC* pUnit : vecAllies) {
        if (pUnit == GetAbilityCasterOutOfLine(this))
            continue;
        if (GetModifierMaximumRange(pUnit->m_pModifierManager, MODIFIER_PROPERTY_DISABLE_HEALING, g_DefaultModifierParams) == 1.0f)
            continue;
        if (pUnit->m_bIsPlaceableItem)
            continue;
        if (GetHealthPercent(pUnit) >= nLowestPct)
            continue;
        if (!bAllowSummon && IsRegularSummon(pUnit))
            continue;
        nLowestPct = GetHealthPercent(pUnit);
        pBest = pUnit;
    }
    if (!pBest)
        return GetAbilityCaster(this);
    return pBest;
}

// ---- 3. CDAC_Ability_Tiny_Toss::GetCastTargetPosition (server.dll:0x0e39b0, 1,432 B, 3 chunks) ----
class CDAC_Ability_Tiny_Toss : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    CUtlVector<int32_t> m_vecSpecial0; // +0x538
    CUtlVector<int32_t> m_vecSpecial1; // +0x550
    CUtlVector<int32_t> m_vecSpecial2; // +0x568
    CDAC_NPC* m_pLandingTarget;        // +0x580
};
static_assert(offsetof(CDAC_Ability_Tiny_Toss, m_pLandingTarget) == 0x580,
              "CDAC_Ability_Tiny_Toss::m_pLandingTarget");

Vector CDAC_Ability_Tiny_Toss::GetCastTargetPosition()
{
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum,
        2,
        0x37,
        0x1400000,
        EntityAbsOrigin(GetAbilityCaster(this)),
        FIND_FARTHEST);
    if (vecEnemies.Count() == 0)
        return vec3_invalid;

    for (CDAC_NPC* pEnemy : vecEnemies) {
        if (IsRegularSummon(pEnemy))
            continue;
        DACCellSearchOptions_t opts;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(CopyEntityAbsOrigin(pEnemy), 1, opts);
        if (pCell) {
            m_pLandingTarget = pEnemy;
            return BoardPositionToWorld(pCell->m_Position);
        }
    }

    for (CDAC_NPC* pEnemy : vecEnemies) {
        DACCellSearchOptions_t opts;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(CopyEntityAbsOrigin(pEnemy), 1, opts);
        if (pCell) {
            m_pLandingTarget = pEnemy;
            return BoardPositionToWorld(pCell->m_Position);
        }
    }

    DACCellSearchOptions_t opts(CopyEntityAbsOrigin(GetAbilityParentEntity(this)));
    CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(CopyEntityAbsOrigin(GetAbilityParentEntity(this)), 8, opts);
    if (pCell) {
        m_pLandingTarget = nullptr;
        return BoardPositionToWorld(pCell->m_Position);
    }
    return vec3_invalid;
}

// ---- 4. CDAC_NaturesProphet_Summon::GetCastTargetPosition (server.dll:0x11e7a0, 1,066 B, 9 chunks) ----
class CDAC_NaturesProphet_Summon : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    CUtlVector<int32_t> m_vecSpecial0;    // +0x538
    CUtlVector<int32_t> m_vecBacklineMode; // +0x550
};
static_assert(offsetof(CDAC_NaturesProphet_Summon, m_vecBacklineMode) == 0x550,
              "CDAC_NaturesProphet_Summon::m_vecBacklineMode");

Vector CDAC_NaturesProphet_Summon::GetCastTargetPosition()
{
    CDAC_NPC* pTarget = GetAbilityCaster(this);
    if (GetLevelSpecialValue(m_vecBacklineMode, m_iLevel) > 0) {
        int nTargetRow = (GetAbilityParentEntity(this)->m_iTeamNum == 2) ? 7 : 0;
        int nBestDist = 99999;
        for (CDAC_NPC* pEnemy : FindUnits(
                 GetAbilityCaster(this)->m_iTeamNum,
                 2,
                 0x37,
                 0,
                 vec3_invalid,
                 FIND_ANY_ORDER)) {
            int nDist = abs(WorldToBoardCell(EntityAbsOrigin(pEnemy)).m_nRow - nTargetRow);
            if (nDist < nBestDist) {
                nBestDist = nDist;
                pTarget = pEnemy;
            }
        }
    }

    DACCellSearchOptions_t opts;
    CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(CopyEntityAbsOrigin(pTarget), 2, opts);
    if (!pCell)
        return vec3_invalid;
    return BoardPositionToWorld(pCell->m_Position);
}

// ---- 5. CDAC_Modifier_CrystalMaiden_BrillianceAura::OnIntervalThink (server.dll:0x12abd0, 951 B, 8 chunks) ----
class CDAC_Modifier_CrystalMaiden_BrillianceAura : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nManaPerTick; // +0x840
};
static_assert(offsetof(CDAC_Modifier_CrystalMaiden_BrillianceAura, m_nManaPerTick) == 0x840,
              "CDAC_Modifier_CrystalMaiden_BrillianceAura::m_nManaPerTick");

void CDAC_Modifier_CrystalMaiden_BrillianceAura::OnIntervalThink()
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (!pCaster || !pCaster->IsAlive()) {
        FUN_2a2d00(this, false);
        return;
    }
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return;

    CUtlVector<CDAC_NPC*> vecAllies = FindUnits(
        GetModifierCaster(this)->m_iTeamNum,
        1,
        0x37,
        0x8000,
        vec3_invalid,
        FIND_ANY_ORDER);
    CDAC_ParticleManager* pPM = g_pDACParticleManager;
    pPM->ReleaseParticleIndex(pPM->CreateParticle(CDACParticleCreateInfo(
        "particles/units/heroes/hero_crystalmaiden/cm_brilliance_aura.vpcf",
        1,
        GetModifierCaster(this),
        nullptr,
        nullptr)));
    for (CDAC_NPC* pAlly : vecAllies) {
        FUN_2b4580(pAlly, static_cast<float>(m_nManaPerTick));
        CDAC_ParticleManager* pTargetPM = g_pDACParticleManager;
        pTargetPM->ReleaseParticleIndex(pTargetPM->CreateParticle(CDACParticleCreateInfo(
            "particles/units/heroes/hero_crystalmaiden/cm_brilliance_aura_target.vpcf",
            1,
            pAlly,
            nullptr,
            nullptr)));
    }
}

// ---- 6. CDAC_Ability_Puck_IllusoryOrb::FindBestTarget (server.dll:0x0edd50, 846 B, 4 chunks) ----
class CDAC_Ability_Puck_IllusoryOrb : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    CUtlVector<int32_t> m_vecSpecial0; // +0x538
    CUtlVector<int32_t> m_vecRange;    // +0x550
};
static_assert(offsetof(CDAC_Ability_Puck_IllusoryOrb, m_vecRange) == 0x550,
              "CDAC_Ability_Puck_IllusoryOrb::m_vecRange");

void* CDAC_Ability_Puck_IllusoryOrb::FindBestTarget()
{
    float flRange = static_cast<float>(GetLevelSpecialValue(m_vecRange, m_iLevel));
    float flRangeSq = flRange * flRange;
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum,
        2,
        0x37,
        0x400000,
        vec3_invalid,
        FIND_ANY_ORDER);
    if (vecEnemies.Count() == 0)
        return nullptr;

    for (CDAC_NPC* pEnemy : vecEnemies) {
        if (IsRegularSummon(pEnemy))
            continue;
        const Vector& vCaster = EntityAbsOrigin(FUN_3a4080(this));
        const Vector& vEnemy = EntityAbsOrigin(pEnemy);
        if (vEnemy.DistToSqr(vCaster) <= flRangeSq)
            return pEnemy;
    }

    for (CDAC_NPC* pEnemy : vecEnemies) {
        const Vector& vCaster = EntityAbsOrigin(FUN_3a4080(this));
        const Vector& vEnemy = EntityAbsOrigin(pEnemy);
        if (vEnemy.DistToSqr(vCaster) <= flRangeSq)
            return pEnemy;
    }
    return nullptr;
}

// ---- Shipped callers of FindUnitsInCellRange, recorded from server_dac_find_units_in_cell_range_callers_ltcg.cpp: 0x3966e0, 0x2f9620, 0x395550 ----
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

class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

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


// ---- 7. CDAC_Ability_Lich_FrostShield::FindBestTarget (server.dll:0x306190, 1,193 B, 4 chunks) ----
void* CDAC_Ability_Lich_FrostShield::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecAllies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum,
        1,
        0,
        0,
        vec3_invalid,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecAllies) {
        if (EntityFromHandle(pUnit->m_hSummonOwner) && !pUnit->m_bSpecialSummon)
            continue;
        const bool bNeedsNoShield = pUnit->m_iHealth < 100
            || static_cast<float>(pUnit->m_iHealth) > static_cast<float>(pUnit->GetMaxHealth()) * 0.99f;
        if (bNeedsNoShield)
            continue;
        int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
        const Vector& vecUnitOrigin = EntityAbsOrigin(pUnit);
        const CBaseEntity* pMoveParent = FUN_3a4080(this);
        CUtlVector<CDAC_NPC*> vecEnemies = FindUnitsInCellRange(
            pMoveParent->m_iTeamNum,
            vecUnitOrigin,
            nRadius,
            2,
            0x37,
            0,
            FIND_ANY_ORDER);
        if (vecEnemies.Count() != 0)
            return pUnit;
    }

    for (CDAC_NPC* pUnit : vecAllies) {
        if (EntityFromHandle(pUnit->m_hSummonOwner) && !pUnit->m_bSpecialSummon)
            continue;
        int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
        const Vector& vecUnitOrigin = EntityAbsOrigin(pUnit);
        const CBaseEntity* pMoveParent = FUN_3a4080(this);
        CUtlVector<CDAC_NPC*> vecEnemies = FindUnitsInCellRange(
            pMoveParent->m_iTeamNum,
            vecUnitOrigin,
            nRadius,
            2,
            0x37,
            0,
            FIND_ANY_ORDER);
        if (vecEnemies.Count() != 0)
            return pUnit;
    }

    return nullptr;
}

// ---- 8. CDAC_Ability_Meepo_Poof::GetCastTargetPosition (server.dll:0x2fdac0, 1,919 B, 3 chunks) ----
class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
};
static_assert(offsetof(CDAC_Ability_Meepo_Poof, m_vecRadius) == 0x550,
              "CDAC_Ability_Meepo_Poof::m_vecRadius");

Vector CDAC_Ability_Meepo_Poof::GetCastTargetPosition()
{
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum,
        2,
        0x37,
        0x400000,
        EntityAbsOrigin(GetAbilityCaster(this)),
        FIND_ANY_ORDER);
    if (vecEnemies.Count() == 0)
        return vec3_invalid;

    for (CDAC_NPC* pEnemy : vecEnemies) {
        if (EntityFromHandle(pEnemy->m_hSummonOwner) && !pEnemy->m_bSpecialSummon)
            continue;
        DACCellSearchOptions_t opts;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(
            CopyEntityAbsOrigin(pEnemy), GetLevelSpecialValue(m_vecRadius, m_iLevel), opts);
        if (pCell)
            return BoardPositionToWorld(pCell->m_Position);
    }

    for (CDAC_NPC* pEnemy : vecEnemies) {
        DACCellSearchOptions_t opts;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(
            CopyEntityAbsOrigin(pEnemy), GetLevelSpecialValue(m_vecRadius, m_iLevel), opts);
        if (pCell)
            return BoardPositionToWorld(pCell->m_Position);
    }

    {
        int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
        CUtlVector<CDAC_NPC*> vecNearby = FindUnitsInCellRange(
            GetAbilityCaster(this)->m_iTeamNum,
            EntityAbsOrigin(GetAbilityCaster(this)),
            nRadius,
            2,
            0x37,
            0xc00000,
            FIND_ANY_ORDER);
        if (vecNearby.Count() > 0)
            return EntityAbsOrigin(GetAbilityCaster(this));
    }

    return vec3_invalid;
}

