// src: RTTI CDAC_Ability_Jull_Beeftron (anchor), CDAC_Ability_SpiritBreaker_ChargeOfDarkness (anchor),
//      CDAC_Modifier_JullPassive (anchor), CDAC_Ability_Anessix_Passive (0x354f70);
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0),
//      "armor_per_enemy".
// Authentic /GL LTCG unit-search caller group (Wave 3e, game code, 14.29.30148 valve /Ob3
// /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include /Iwork/protos/gen
// /Iwork/vendor/protobuf-3.5.1/src):
// Reuses the real FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules bodies and three minimal
// anchor callers (not re-harvested here) plus leaf IPRA helpers CDAC_Modifier::GetParent() (0x2a4660) and
// CDAC_Ability::GetCaster() (0x0cc320).

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_board_grid.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_pathfinder.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_dac_ability_cast.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

// src: server.dll:0x2a4660 (86 B leaf) - out-of-line parent lookup (preserves r10 and xmm regs under /GL)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

// src: server.dll:0x0cc320 (leaf) - out-of-line ability caster lookup
CDAC_NPC* Server_AbilityGetCaster(const CDAC_Ability* pAbility)
{
    return GetAbilityCaster(pAbility);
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

// ---- CDAC_Ability_Anessix_Passive (server.dll:0x354f70, 1,536 B, 7 chunks, vtable slot 220) ----
class CDAC_Ability_Anessix_Passive : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;
};

// src: guess - find the cell one step toward the closest enemy, falling back to an adjacent open cell.
Vector CDAC_Ability_Anessix_Passive::GetCastTargetPosition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        8,
        2,
        0x37,
        0,
        FIND_CLOSEST);

    if (vecUnits.Count() != 0) {
        Vector vDir;
        vDir = EntityAbsOrigin(vecUnits[0]) - EntityAbsOrigin(GetAbilityCaster(this));
        vDir.NormalizeInPlace();

        DACBoardCell_t cell = WorldToBoardCell(EntityAbsOrigin(GetAbilityCaster(this)) + vDir * 128.0f);
        DACBoardPosition_t pos;
        pos.x = cell.m_nRow;
        pos.y = cell.m_nColumn;
        CDAC_PathfindingCell* pCell = g_DACPathfinder.GetCell(pos);
        if (pCell->m_bReserved) {
            DACCellSearchOptions_t opts;
            pCell = g_DACPathfinder.FindOpenCell(CopyEntityAbsOrigin(GetAbilityCaster(this)), 1, opts);
        }

        if (pCell)
            return BoardPositionToWorld(pCell->m_Position);
    }

    return vec3_invalid;
}
