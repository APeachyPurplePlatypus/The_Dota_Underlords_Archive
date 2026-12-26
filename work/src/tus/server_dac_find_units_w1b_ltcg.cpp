// src: RTTI CDAC_Ability_Jull_Beeftron (anchor), CDAC_Ability_Enchantress_NaturesAttendants (anchor),
//      CDAC_Ability_Morphling_Waveform (0x0e24e0), CDAC_Ability_Tiny_Toss (0x0e3f50),
//      CDAC_Modifier_Alchemist_AcidSpray_Thinker (0x0efe50);
//      str "FindUnitsInCellRange" (0x0cb2d0), "SortUnitsVectorByFindRules" (0x0caba0).
// Authentic /GL LTCG unit-search caller group (batch 2, game code, 14.29.30148 valve /Ob3
// /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include /Iwork/protos/gen
// /Iwork/vendor/protobuf-3.5.1/src):
// Keeps FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules in-TU with minimal anchor
// callers (Jull_Beeftron + Enchantress_NaturesAttendants) so MSVC whole-program escape analysis
// elides dead stores in each caller's inline ~CUtlVector while keeping all FindUnitsInCellRange
// parameters live.

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_board_grid.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_modifier_lifecycle_ops.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
CDAC_NPC* Server_AbilityGetCaster(const CDAC_Ability* pAbility); // src: server.dll:0x0cc320

// src: guess - resolve m_hCaster and check the DAC NPC flag (server.dll:0x0f2940).
// Kept in-TU so LTCG IPRA sees it does not clobber r10 in modifier OnIntervalThink callers.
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

// ---- Anchor 1: CDAC_Ability_Jull_Beeftron (keeps nTypeFilter live alongside 0x37 callers) ----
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

// ---- Anchor 2: CDAC_Ability_Enchantress_NaturesAttendants (keeps nTeamFilter/nFlagFilter live) ----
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

// src: guess - anchor caller keeping nTeamFilter/nFlagFilter live in LTCG.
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

// ---- 1. CDAC_Ability_Morphling_Waveform (server.dll:0x0e24e0, 825 B, vtable slot 220) ----
class CDAC_Ability_Morphling_Waveform : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;

    int32_t m_nProjectileID;             // +0x538 (src: guess - destroyed in OnSpellStart 0x0e28c8)
    Vector m_vTargetPosition;            // +0x53c (src: guess - written in OnSpellStart 0x0e2b38)
    int32_t m_nParticleIndex;            // +0x548 (src: guess - cleared to -1 in OnSpellStart 0x0e2836)
    CUtlVector<int32_t> m_vecSpeed;      // +0x550 ("speed")
    CUtlVector<int32_t> m_vecWidth;      // +0x568 ("width")
    CUtlVector<int32_t> m_vecDamage;     // +0x580 ("damage")
    CUtlVector<int32_t> m_vecDistanceCells; // +0x598 ("distance_cells")
};
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_vecDistanceCells) == 0x598,
              "CDAC_Ability_Morphling_Waveform::m_vecDistanceCells offset");

// src: guess - find an open cell adjacent to the farthest enemy within distance_cells.
Vector CDAC_Ability_Morphling_Waveform::GetCastTargetPosition()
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

    for (CDAC_NPC* pUnit : vecUnits) {
        Vector vCasterOrigin = EntityAbsOrigin(Server_AbilityGetCaster(this));
        DACCellSearchOptions_t opts;
        opts.m_vecSortOrigin = vCasterOrigin;
        opts.m_pIgnoreUnit = nullptr;
        opts.m_nFlags = 0;

        CDAC_PathfindingCell* pCell = g_DACPathfinder.FindOpenCell(EntityAbsOrigin(pUnit), 1, opts);
        if (pCell && !pCell->m_bReserved)
            return BoardPositionToWorld(pCell->m_Position);
    }

    return vec3_invalid;
}

// ---- 2. CDAC_Ability_Tiny_Toss (server.dll:0x0e3f50, 681 B, vtable slot 218) ----
class CDAC_Ability_Tiny_Toss : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    CUtlVector<int32_t> m_vecDamage;       // +0x538 ("damage")
    CUtlVector<int32_t> m_vecDamageRadius; // +0x550 ("damage_radius")
    CUtlVector<float> m_vecStunDuration;   // +0x568 ("stun_duration")
    CDAC_NPC* m_pLastTossTarget;           // +0x580 (src: guess - avoided when multiple targets exist)
};
static_assert(offsetof(CDAC_Ability_Tiny_Toss, m_pLastTossTarget) == 0x580,
              "CDAC_Ability_Tiny_Toss::m_pLastTossTarget offset");

// src: guess - find a castable adjacent enemy, avoiding m_pLastTossTarget if another exists.
void* CDAC_Ability_Tiny_Toss::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0x1c00000,
        FIND_ANY_ORDER);

    for (int i = vecUnits.Count() - 1; i >= 0; --i) {
        if (!CanCastOnTarget(vecUnits[i]))
            vecUnits.Remove(i);
    }

    if (vecUnits.Count() == 0)
        return nullptr;

    if (vecUnits.Count() > 1 && m_pLastTossTarget)
        vecUnits.FindAndRemove(m_pLastTossTarget);

    return vecUnits[0];
}

// ---- 3. CDAC_Modifier_Alchemist_AcidSpray_Thinker (server.dll:0x0efe50, 532 B) ----
class CDAC_Modifier_Alchemist_AcidSpray_Thinker : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    // src: str - OnCreated at 0x0efc10 reads "damage", "radius", "armor_reduction", "duration", "position".
    int m_nDamage;
    int m_nRadius;
    int m_nParticleIndex; // src: guess - passed to SetParticleControl
    int m_nArmorReduction;
    float m_flDuration;
    Vector m_vecPosition;
};
static_assert(offsetof(CDAC_Modifier_Alchemist_AcidSpray_Thinker, m_vecPosition) == 0x854,
              "CDAC_Modifier_Alchemist_AcidSpray_Thinker::m_vecPosition offset");

// src: guess - damage nearby non-invulnerable enemies while the caster exists.
void CDAC_Modifier_Alchemist_AcidSpray_Thinker::OnIntervalThink()
{
    if (!LookupModifierCaster(this)) {
        FUN_2a2d00(this, false);
        return;
    }

    auto vecUnits = FindUnitsInCellRange(m_iTeam, m_vecPosition, m_nRadius, 2, 0x37, 0x4000000, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        if (static_cast<bool>((static_cast<uint64_t>(pUnit->m_nUnitState64) >> MODIFIER_STATE_INVULNERABLE) & 1u))
            continue;

        DACJullHappyHourDetail::ApplyModifierDamage(
            Server_ModifierGetCasterHelper(this), pUnit, LookupModifierAbility(this),
            static_cast<float>(m_nDamage), 1, 8, 0);
    }
}
