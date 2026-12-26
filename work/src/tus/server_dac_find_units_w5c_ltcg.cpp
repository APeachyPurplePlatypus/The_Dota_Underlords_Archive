// src: RTTI CDAC_Modifier_AirStrikeDamageDelay (0x393710); str "modifier_on_fire", "duration", "hobgen_airstrike_dot_talent".
// /GL group of unit searches (game recipe 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include
// /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src). Every caller in the group is a function of server.dll and has its bytes in this link:
// Jull_Beeftron 0x3966e0, SpiritBreaker_ChargeOfDarkness 0x2f9620, JullPassive 0x395550 (recorded from
// server_dac_find_units_in_cell_range_callers_ltcg.cpp). Callees: UnitFilter 0x0ca640, FindUnits 0x0cae00, FindUnitsInCellRange 0x0cb2d0,
// FUN_1f5360, SortUnitsVectorByFindRules 0x0caba0, the GetCaster leaf 0x0f2940.

#define GAME_DLL
#include <stdlib.h>

#include "../server.dll/0x0ca640_UnitFilter.cpp"
#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_board_grid.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/tier1/utlstringbuilder.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);         // src: server.dll:0x0b49a0
CDAC_Modifier* DAC_AddTalentModifier(const char* pszTalentName, CDAC_NPC* pCaster, CDAC_NPC* pTarget,
                                     CDAC_Ability* pAbility);         // src: server.dll:0x34d240

extern CDAC_Pathfinder g_DACPathfinder; // src: server.dll:0x12751d0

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

// src: server.dll:0x0cae00 (verbatim from server_unit_search_ltcg.cpp; /GL eliminates dead nTypeFilter r9d)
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

// src: server.dll:0x0f2940 (out-of-line CDAC_Modifier::GetCaster leaf, 93 B); LTCG IPRA preserves r10 across call
CDAC_NPC* GetModifierCasterOutOfLine(CDAC_Modifier* pMod)
{
    return ToDACNPC(EntityFromHandle(pMod->m_hCaster));
}

// ---- Shipped callers of FindUnitsInCellRange, recorded from another group: 0x3966e0, 0x2f9620, 0x395550 ----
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

// ---- 1. CDAC_Modifier_AirStrikeDamageDelay::OnIntervalThink (server.dll:0x393710, 1,126 B, 5 chunks) ----
class CDAC_Modifier_AirStrikeDamageDelay : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nDamage;      // +0x840 ("damage")
    float m_flFireDuration; // +0x844 ("fire_duration")
    int32_t m_nRow;         // +0x848 ("row")
    int32_t m_nCol;         // +0x84c ("col")
    int32_t m_nRange;       // +0x850 ("range")
};
static_assert(offsetof(CDAC_Modifier_AirStrikeDamageDelay, m_nRange) == 0x850,
              "CDAC_Modifier_AirStrikeDamageDelay::m_nRange");

void CDAC_Modifier_AirStrikeDamageDelay::OnIntervalThink()
{
    Vector vPos = BoardPositionToWorld(CDAC_Pathfinder::ClampPosition(m_nRow, m_nCol));
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierParent(this)->m_iTeamNum,
        vPos,
        m_nRange,
        2,
        0x37,
        0x4000000,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        if (!HasModifierState(pUnit, static_cast<modifierstate>(9))) {
            KeyValues kv("modifier_on_fire");
            kv.SetFloat("duration", m_flFireDuration);
            CDAC_Ability* pAbility = GetModifierAbility(this);
            pUnit->AddNewModifier(GetModifierCasterOutOfLine(this), pAbility, "modifier_on_fire", &kv, false);
            CDAC_Ability* pAbility2 = GetModifierAbility(this);
            DAC_AddTalentModifier("hobgen_airstrike_dot_talent", GetModifierCasterOutOfLine(this), pUnit, pAbility2);
            CDAC_Ability* pAbility3 = GetModifierAbility(this);
            FUN_2b65f0(GetModifierCasterOutOfLine(this), pUnit, pAbility3, static_cast<float>(m_nDamage),
                       DAMAGE_TYPE_PURE, 0, 0);
        }
    }
    FUN_2a2d00(this, false);
}
