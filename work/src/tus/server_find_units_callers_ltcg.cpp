// src: RTTI CDAC_Modifier_UnderlordExtraHype (vtable slot 68, server.dll:0x2c10c0), CDAC_Ability_Omniknight_Purification (0x118a80),
//      CDAC_Ability_Tiny_Toss (0x0e39b0); str "modifier_underlord_empower_animation", "duration"
// Link group around FindUnits (0x0cae00) and the sort of its result (0x0caba0), both with their real sources. The object build of 0x2c10c0 passes
// nTypeFilter in r9d and uses other registers around the result vector; shipped callers do not pass it, because FindUnits does not read it.
// Omniknight and Tiny_Toss are recorded callers with another team filter, flags, position and order, so those parameters stay.
// FindUnits and FindUnitsInRadius (0x0cb4f0) do NOT match in this link: it expands the sort in them, shipped calls it. Their rows belong to
// server_unit_search_ltcg.group.json, where they match. The sort has no row: its callee 0x201190 (std::_Sort_unchecked) does not match.
#define GAME_DLL
#include "server_unit_search_ltcg.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"

#include "../server.dll/include/dac_board_grid.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/dac_modifier_handles.h"
#include "../server.dll/include/dac_modifier_minimum.h"
#include "../server.dll/include/h1_dac_modifier_helpers.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/tier1/keyvalues.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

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

// server.dll:0x118a80 (939 B)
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

// server.dll:0x0e39b0 (1,432 B)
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

// An underlord without a running ability plays its empower animation while the board has an enemy.
class CDAC_Modifier_UnderlordExtraHype : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x2c10c0
};

// server.dll:0x2c10c0 (840 B)
void CDAC_Modifier_UnderlordExtraHype::OnCreated(KeyValues* pKV)
{
    if (EntityFromHandle(GetModifierParent(this)->m_hAbility))
        return;
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(GetModifierParent(this)->m_iTeamNum, 2, 0x37, 0, vec3_invalid, FIND_ANY_ORDER);
    if (vecEnemies.Count() > 0) {
        KeyValues kv("modifier_underlord_empower_animation");
        kv.SetFloat("duration", 1.5f);
        GetParentUnit(this)->AddNewModifier(GetParentUnit(this), nullptr, "modifier_underlord_empower_animation", &kv, false);
    }
}
