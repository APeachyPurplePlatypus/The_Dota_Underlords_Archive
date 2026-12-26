// src: RTTI CDAC_Ability_Jull_Beeftron (anchor), CDAC_Ability_SpiritBreaker_ChargeOfDarkness (anchor),
//      CDAC_Modifier_JullPassive (0x395c00, anchor + OnIntervalThink);
//      str "FindUnitsInCellRange" (0xcb2d0), "SortUnitsVectorByFindRules" (0xcaba0),
//      "tick_amount", "hype_per_surrounding_unit", "armor_per_enemy".
// Authentic /GL LTCG unit-search caller group (Wave 2, game code, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast):
// Reuses the real FindUnitsInCellRange / FUN_1f5360 / SortUnitsVectorByFindRules bodies and three minimal anchor callers
// (not re-harvested here) so MSVC whole-program analysis keeps all FindUnitsInCellRange parameters live while proving
// each caller's local CUtlVector<CDAC_NPC*> does not escape.

#include <stdlib.h>

#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "source2/dac_item_dtors.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_particlemgr.h"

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

// src: guess - move-assignment swap helper for CUtlVector (matches Source 2 CUtlMemory::Swap + CUtlVector::Swap)
template <class T>
static inline void MoveAssignUtlVector(CUtlVector<T>& dst, CUtlVector<T>&& src)
{
    if (&dst != &src) {
        V_swap(dst.m_Memory.m_nGrowSize, src.m_Memory.m_nGrowSize);
        V_swap(dst.m_Memory.m_pMemory, src.m_Memory.m_pMemory);
        V_swap(dst.m_Memory.m_nAllocationCount, src.m_Memory.m_nAllocationCount);
        V_swap(dst.m_Size, src.m_Size);
    }
}

// ---- Minimal LTCG parameter-variance anchor callers (already matched in Batch 1, not re-harvested) ----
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

// ---- CDAC_Modifier_JullPassive (anchor GetModifierPhysicalArmorBonus + target OnIntervalThink 0x395c00, 599 B) ----
// src: guess - apply a signed hype resource change (server.dll:0x2bf990).
void ModifyHype(CDAC_NPC* pParent, float flAmount);

class CDAC_Modifier_JullPassive : public CDAC_Modifier {
public:
    void OnIntervalThink() override;
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    float m_flTickAmount;             // +0x840 ("tick_amount")
    float m_flHypePerSurroundingUnit; // +0x844 ("hype_per_surrounding_unit")
    float m_flTalentCritProc;         // +0x848
    int32_t m_nArmorPerEnemy;         // +0x84c ("armor_per_enemy")
};
static_assert(offsetof(CDAC_Modifier_JullPassive, m_flTickAmount) == 0x840,
              "CDAC_Modifier_JullPassive::m_flTickAmount offset");
static_assert(offsetof(CDAC_Modifier_JullPassive, m_nArmorPerEnemy) == 0x84c,
              "CDAC_Modifier_JullPassive::m_nArmorPerEnemy offset");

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

// src: guess - grant Jull hype per tick while alive, with a bonus per nearby enemy (server.dll:0x395c00).
void CDAC_Modifier_JullPassive::OnIntervalThink()
{
    if (!GetModifierParent(this)->IsAlive())
        return;

    float flHype = m_flTickAmount;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetModifierParent(this)->m_iTeamNum,
        EntityAbsOrigin(GetModifierParent(this)),
        1,
        2,
        0x37,
        0,
        FIND_ANY_ORDER);
    flHype += vecUnits.Count() * m_flHypePerSurroundingUnit;
    ModifyHype(GetModifierParent(this), flHype * gpGlobals->m_flTickInterval);
}

// ---- CDAC_Item_ArcaneBootsOld (server.dll:0x23e890, 1,170 B, vtable slot 245) ----
// src: guess - server.dll:0x2b4580 (CDAC_NPC::GiveMana)
void GiveUnitMana(CDAC_NPC* pUnit, float flMana);

class CDAC_Item_ArcaneBootsOld : public CDAC_Item {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecReplenishRadius;       // +0x578 src: item key "replenish_radius"
    CUtlVector<int32_t> m_vecReplenishAmount;       // +0x590 src: item key "replenish_amount"
    CUtlVector<int32_t> m_vecManaTriggerPercentage; // +0x5a8 src: item key "mana_trigger_percentage"
};
static_assert(offsetof(CDAC_Item_ArcaneBootsOld, m_vecReplenishRadius) == 0x578,
              "CDAC_Item_ArcaneBootsOld::m_vecReplenishRadius offset");
static_assert(sizeof(CDAC_Item_ArcaneBootsOld) == 0x5c0,
              "CDAC_Item_ArcaneBootsOld size");

// src: str "particles/items_fx/arcane_boots_recipient.vpcf", "particles/items_fx/arcane_boots.vpcf"
void CDAC_Item_ArcaneBootsOld::OnSpellStart()
{
    int32_t nLevel = m_iLevel;
    int32_t nRadius = GetLevelSpecialValue(m_vecReplenishRadius, nLevel);
    int32_t nAmount = GetLevelSpecialValue(m_vecReplenishAmount, nLevel);

    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        1,
        0x37,
        0,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecUnits) {
        GiveUnitMana(pUnit, static_cast<float>(nAmount));
        CDAC_ParticleManager* pParticles = g_pDACParticleManager;
        ParticleIndex_t nFX = pParticles->CreateParticle("particles/items_fx/arcane_boots_recipient.vpcf", 1, pUnit);
        pParticles->ReleaseParticleIndex(nFX);
    }

    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    ParticleIndex_t nCasterFX = pParticles->CreateParticle("particles/items_fx/arcane_boots.vpcf", 1, GetAbilityCaster(this));
    pParticles->ReleaseParticleIndex(nCasterFX);

    CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(EntityFromHandle(GetAbilityCaster(this)->m_hAbility));
    if (pAbility && pAbility->m_bChanneling[0]) {
        pAbility->InterruptChannel();
    }
}
