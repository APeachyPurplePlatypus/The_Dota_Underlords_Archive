// src: RTTI CDAC_Ability_Magnus_3star (0x17c910), CDAC_Ability_Treant_LeechSeed (0x113ac0),
//      CDAC_Ability_Bristleback_QuillSpray (0x159f10), CDAC_Ability_GrannyLizard_ShotgunBlast (0x167290),
//      CDAC_Ability_Luna_Eclipse (0x173cc0), CDAC_Ability_Legion_Commander_Duel (0x13e9c0),
//      CDAC_Ability_Earth_Spirit_Geomagnetic_Grip (0x162880, 0x162a70);
//      sibling LTCG callers CDAC_Ability_Jull_Beeftron, CDAC_Ability_SpiritBreaker_ChargeOfDarkness,
//      CDAC_Modifier_JullPassive;
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0),
//      "debuff_duration", "cast_range", "radius", "armor_per_enemy".
// Authentic /GL LTCG unit-search caller group (server.dll 0x110000..0x220000, game recipe 14.29.30148 valve
// /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include):
// Including the real FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules bodies lets MSVC whole-program
// escape analysis prove that the returned CUtlVector<CDAC_NPC*> never escapes, dropping dead stores in each caller's
// inline ~CUtlVector while authentic callers with varied filter/order arguments keep all FindUnitsInCellRange
// parameters live.

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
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

// ---- CDAC_Ability_Magnus_3star (server.dll:0x17c910, 412 B, vtable slot 236) ----
class CDAC_Ability_Magnus_3star : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// src: guess - castable when at least one enemy is within 1 cell of the caster.
bool CDAC_Ability_Magnus_3star::CheckCastCondition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_Treant_LeechSeed (server.dll:0x113ac0, 418 B, vtable slot 218) ----
class CDAC_Ability_Treant_LeechSeed : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

// src: guess - return first enemy within 1 cell of the caster, or null.
void* CDAC_Ability_Treant_LeechSeed::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);

    if (vecUnits.Count() == 0)
        return nullptr;
    return vecUnits[0];
}

// ---- CDAC_Ability_Bristleback_QuillSpray (server.dll:0x159f10, 472 B, vtable slot 236) ----
class CDAC_Ability_Bristleback_QuillSpray : public CDAC_Ability {
public:
    bool CheckCastCondition() override;

    CUtlVector<int32_t> m_vecRadius; // +0x538 ("radius")
};
static_assert(offsetof(CDAC_Ability_Bristleback_QuillSpray, m_vecRadius) == 0x538,
              "CDAC_Ability_Bristleback_QuillSpray::m_vecRadius offset");

// src: guess - castable when at least one enemy (flag 0x10) is within radius cells of the caster.
bool CDAC_Ability_Bristleback_QuillSpray::CheckCastCondition()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        2,
        0x37,
        0x10,
        FIND_ANY_ORDER);
    return vecUnits.Count() > 0;
}

// ---- CDAC_Ability_GrannyLizard_ShotgunBlast (server.dll:0x167290, 478 B, vtable slot 218) ----
class CDAC_Ability_GrannyLizard_ShotgunBlast : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    bool m_bReady;                          // +0x538 (schema)
    CUtlVector<float> m_vecDebuffDuration;  // +0x540 ("debuff_duration")
    CUtlVector<int32_t> m_vecCastRange;     // +0x558 ("cast_range")
};
static_assert(offsetof(CDAC_Ability_GrannyLizard_ShotgunBlast, m_vecCastRange) == 0x558,
              "CDAC_Ability_GrannyLizard_ShotgunBlast::m_vecCastRange offset");

// src: guess - return first enemy within cast_range cells (flag 0x4000000), or null.
void* CDAC_Ability_GrannyLizard_ShotgunBlast::FindBestTarget()
{
    int32_t nIndex = m_iLevel - 1;
    int32_t nCastRange;
    if (m_vecCastRange.Count() == 0) {
        nCastRange = 0;
    } else {
        nIndex = (nIndex < m_vecCastRange.Count() - 1) ? nIndex : (m_vecCastRange.Count() - 1);
        nCastRange = (nIndex < 0) ? m_vecCastRange[0] : m_vecCastRange[nIndex];
    }
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nCastRange,
        2,
        0x37,
        0x4000000,
        FIND_ANY_ORDER);

    if (vecUnits.Count() > 0)
        return vecUnits[0];
    return nullptr;
}

// ---- CDAC_Ability_Luna_Eclipse (server.dll:0x173cc0, 478 B, vtable slot 218) ----
class CDAC_Ability_Luna_Eclipse : public CDAC_Ability {
public:
    void* FindBestTarget() override;

    CUtlVector<int32_t> m_vecRadius; // +0x538 ("radius")
};
static_assert(offsetof(CDAC_Ability_Luna_Eclipse, m_vecRadius) == 0x538,
              "CDAC_Ability_Luna_Eclipse::m_vecRadius offset");

// src: guess - return first enemy within radius cells of the caster, or null.
void* CDAC_Ability_Luna_Eclipse::FindBestTarget()
{
    int32_t nIndex = m_iLevel - 1;
    int32_t nRadius;
    if (m_vecRadius.Count() == 0) {
        nRadius = 0;
    } else {
        nIndex = (nIndex < m_vecRadius.Count() - 1) ? nIndex : (m_vecRadius.Count() - 1);
        nRadius = (nIndex < 0) ? m_vecRadius[0] : m_vecRadius[nIndex];
    }
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);

    if (vecUnits.Count() == 0)
        return nullptr;
    return vecUnits[0];
}

// ---- CDAC_Ability_Legion_Commander_Duel (server.dll:0x13e9c0, 490 B, vtable slot 236) ----
class CDAC_Ability_Legion_Commander_Duel : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// src: guess - castable when any enemy within 1 cell (flag 0x400000) satisfies CanCastOnTarget.
bool CDAC_Ability_Legion_Commander_Duel::CheckCastCondition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0x400000,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        if (CanCastOnTarget(pUnit))
            return true;
    }
    return false;
}

// ---- CDAC_Ability_Earth_Spirit_Geomagnetic_Grip (server.dll:0x162880 & 0x162a70, vtable slots 236 & 218) ----
class CDAC_Ability_Earth_Spirit_Geomagnetic_Grip : public CDAC_Ability {
public:
    void* FindBestTarget() override;
    bool CheckCastCondition() override;
};

// src: guess - castable when any enemy within 1 cell (flag 0x10) satisfies CanCastOnTarget.
bool CDAC_Ability_Earth_Spirit_Geomagnetic_Grip::CheckCastCondition()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0x10,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        if (CanCastOnTarget(pUnit))
            return true;
    }
    return false;
}

// src: guess - find enemy within 1 cell (flag 0x10), preferring caster's current enemy if castable and in range.
void* CDAC_Ability_Earth_Spirit_Geomagnetic_Grip::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        1,
        2,
        0x37,
        0x10,
        FIND_ANY_ORDER);

    if (vecUnits.Count() == 0)
        return nullptr;

    CDAC_NPC* pTarget = GetAbilityCaster(this)->GetCurrentEnemy();
    if (CanCastOnTarget(pTarget) && vecUnits.Find(pTarget) >= 0)
        return pTarget;

    return vecUnits[0];
}
