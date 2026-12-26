// src: RTTI CDAC_Ability_Jull_Beeftron (anchor), CDAC_Ability_SpiritBreaker_ChargeOfDarkness (anchor),
//      CDAC_Modifier_JullPassive (anchor), CDAC_Modifier_Synergy_Brutal (0x341480);
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0),
//      "modifier_brutalized", "armor_per_enemy".
// Authentic /GL LTCG unit-search caller group (Wave 3c, game code, 14.29.30148 valve /Ob3
// /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include /Iwork/protos/gen
// /Iwork/vendor/protobuf-3.5.1/src):
// Reuses the real FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules bodies and three minimal
// anchor callers (not re-harvested here) plus leaf IPRA helpers CDAC_Modifier::GetParent() (0x2a4660) and
// Server_ModifierGetCasterHelper (0x0f2940).

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
int FUN_2b0a60(CDAC_NPC* pUnit); // src: server.dll:0x2b0a60 (CDAC_NPC::GetAttackRange in board cells)

// src: server.dll:0x2a4660 (86 B leaf) - out-of-line parent lookup (preserves r10 and xmm regs under /GL)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

// src: guess - resolve m_hCaster and check the DAC NPC flag (server.dll:0x0f2940, leaf IPRA helper)
CDAC_NPC* Server_ModifierGetCasterHelper(CDAC_Modifier* pSelf)
{
    return GetModifierCaster(pSelf);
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

// ---- Minimal LTCG parameter-variance anchor callers (not re-harvested) ----
class CDAC_Ability_Jull_Beeftron : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// src: guess - anchor caller keeping nTypeFilter live in LTCG.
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

// src: guess - anchor caller keeping nOrder=FIND_FARTHEST live in LTCG.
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

// src: guess - anchor caller keeping nTeamFilter=3 live in LTCG.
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

// ---- CDAC_Modifier_Synergy_Brutal (server.dll:0x341480, 906 B, 3 chunks) ----
class CDAC_Modifier_Synergy_Brutal : public CDAC_Modifier_Synergy {
public:
    CModifierFunctionResult OnValidateTargetReportInvalid(const CModifierParams& params);

    CUtlVector<float> m_vecDebuffDuration;     // +0x850 ("debuff_duration")
    CUtlVector<int32_t> m_vecDamageReduction;  // +0x868 ("damage_reduction")
    CUtlVector<int32_t> m_vecInitialDamage;    // +0x880 ("initial_damage")
    bool m_bAttackInProgress;                  // +0x898
};
static_assert(offsetof(CDAC_Modifier_Synergy_Brutal, m_bAttackInProgress) == 0x898,
              "CDAC_Modifier_Synergy_Brutal::m_bAttackInProgress offset");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID (225); str "modifier_brutalized"
CModifierFunctionResult CDAC_Modifier_Synergy_Brutal::OnValidateTargetReportInvalid(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 1.0f;

    if (m_bAttackInProgress)
        return 0.0f;

    int nRange = FUN_2b0a60(GetModifierParent(this));
    bool bFoundTarget = false;
    bool bTargetBrutalized = false;
    bool bOtherNonBrutalized = false;

    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierParent(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierParent(this)),
        nRange,
        2,
        0x37,
        0x10,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        if (GetParent()->CanAttackTarget(pUnit, 0)) {
            if (pUnit == pTarget) {
                bFoundTarget = true;
                if (pUnit->m_pModifierManager->FindModifierByName("modifier_brutalized", nullptr))
                    bTargetBrutalized = true;
            } else if (!pUnit->m_pModifierManager->FindModifierByName("modifier_brutalized", nullptr)) {
                bOtherNonBrutalized = true;
            }
        }
    }

    if (bFoundTarget && !bTargetBrutalized)
        return 0.0f;
    if (bOtherNonBrutalized)
        return 1.0f;
    return 0.0f;
}
