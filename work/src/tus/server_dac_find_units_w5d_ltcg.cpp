// src: RTTI CDAC_Modifier_Hobgen_BurningDownTheHouse (0x391820), CDAC_Ability_Enno_AirBrawl (0x385f10), CDAC_Item_ArcaneBoots (0x2243c0);
//      str "modifier_on_fire", "modifier_enno_airbrawl_self", "particles/items_fx/arcane_boots_recipient.vpcf",
//      "modifier_arcane_boots_armor_buff", "modifier_arcane_boots_spell_damage_buff".
// /GL group of unit searches (game recipe 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include
// /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src). Every caller in the group is a function of server.dll and has its bytes in this link:
// Jull_Beeftron 0x3966e0, SpiritBreaker_ChargeOfDarkness 0x2f9620, JullPassive 0x395550 (recorded from
// server_dac_find_units_in_cell_range_callers_ltcg.cpp). Callees: UnitFilter 0x0ca640, FindUnits 0x0cae00, FindUnitsInCellRange 0x0cb2d0,
// FUN_1f5360, SortUnitsVectorByFindRules 0x0caba0, the GetCaster leaf 0x0cc320.

#define GAME_DLL
#include <stdlib.h>

#include "../server.dll/0x0ca640_UnitFilter.cpp"
#include "dac_unit_search.cpp"
#include "../server.dll/0x0caba0_SortUnitsVectorByFindRules.cpp"
#include "../server.dll/include/dac_board_grid.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/dac_unit_speech.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "source2/dac_item_dtors.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/tier1/utlstringbuilder.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                                   // src: server.dll:0x0b49a0
void FUN_2b4580(CDAC_NPC* pUnit, float flMana);                                                 // src: guess - server.dll:0x2b4580
CDAC_Modifier* FUN_298c50(CDAC_ModifierManager* pMgr, const char* pszName, CDAC_NPC* pCaster);  // src: guess - server.dll:0x298c50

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

// src: server.dll:0x0cc320 (out-of-line CDAC_Ability::GetCaster leaf); LTCG IPRA preserves r10 across call
CDAC_NPC* GetAbilityCasterOutOfLine(const CDAC_Ability* pAbility)
{
    return ToDACNPC(GameEntityFromHandle(pAbility->m_hOwnerEntity));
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

// ---- 1. CDAC_Modifier_Hobgen_BurningDownTheHouse::OnAttackLanded (server.dll:0x391820, 1,491 B, 5 chunks) ----
class CDAC_Modifier_Hobgen_BurningDownTheHouse : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);
};

CModifierFunctionResult CDAC_Modifier_Hobgen_BurningDownTheHouse::OnAttackLanded(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker && pAttacker == GetModifierParent(this)) {
        CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
        if (pTarget && HasModifierState(pTarget, MODIFIER_STATE_ON_FIRE)) {
            CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
                ToDACNPC(EntityFromHandle(params.htarget))->m_iTeamNum,
                EntityAbsOrigin(pTarget),
                1,
                1,
                0x37,
                0,
                FIND_ANY_ORDER);
            vecUnits.FindAndFastRemove(ToDACNPC(EntityFromHandle(params.htarget)));
            for (CDAC_NPC* pUnit : vecUnits) {
                if (HasModifierState(pUnit, MODIFIER_STATE_ON_FIRE))
                    return 0.0f;
            }
            if (vecUnits.Count() != 0) {
                CDAC_NPC* pChosen = vecUnits[RandomInt(0, static_cast<int>(vecUnits.end() - vecUnits.begin()) - 1)];
                if (pChosen) {
                    KeyValues kv("modifier_on_fire");
                    kv.SetFloat("duration", 3.0f);
                    CDAC_Ability* pAbility = GetModifierAbility(this);
                    pChosen->AddNewModifier(GetModifierParent(this), pAbility, "modifier_on_fire", &kv, false);
                }
            }
        }
    }
    return 0.0f;
}

// ---- 2. CDAC_Ability_Enno_AirBrawl::OnSpellStart (server.dll:0x385f10, 956 B, 6 chunks) ----
class CDAC_Ability_Enno_AirBrawl : public CDAC_Ability {
public:
    void OnSpellStart() override;

    int32_t m_nSearchFlags; // +0x538
};
static_assert(offsetof(CDAC_Ability_Enno_AirBrawl, m_nSearchFlags) == 0x538,
              "CDAC_Ability_Enno_AirBrawl::m_nSearchFlags");

void CDAC_Ability_Enno_AirBrawl::OnSpellStart()
{
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityParentEntity(this)),
        8,
        2,
        0x37,
        m_nSearchFlags,
        FIND_ANY_ORDER);
    if (vecUnits.Count() != 0) {
        KeyValues kv("modifier_enno_airbrawl_self");
        GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_enno_airbrawl_self", &kv, false);
    }
    FUN_332ed0(&g_UnitSpeech, GetAbilityCaster(this), nullptr, GetAbilityName(this));
}

// ---- 3. CDAC_Item_ArcaneBoots::OnSpellStart (server.dll:0x2243c0, 1,966 B, 8 chunks) ----
void CDAC_Item_ArcaneBoots::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecReplenishRadius, m_iLevel);
    int32_t nAmount = GetLevelSpecialValue(m_vecReplenishAmount, m_iLevel);
    int32_t nSupportAmount = GetLevelSpecialValue(m_vecSupportReplenishAmount, m_iLevel);
    int32_t nDefArmor = GetLevelSpecialValue(m_vecDefensiveArmor, m_iLevel);
    int32_t nOffSpellAmp = GetLevelSpecialValue(m_vecOffensiveSpellAmp, m_iLevel);
    float flOffDuration = GetLevelSpecialValue(m_vecOffensiveDuration, m_iLevel);
    float flDefDuration = GetLevelSpecialValue(m_vecDefensiveDuration, m_iLevel);

    CUtlVector<CDAC_NPC*> vecAllies = FindUnitsInCellRange(
        GetAbilityCaster(this)->m_iTeamNum,
        EntityAbsOrigin(GetAbilityCaster(this)),
        nRadius,
        1,
        0x37,
        0,
        FIND_ANY_ORDER);

    for (CDAC_NPC* pUnit : vecAllies) {
        if (HasSupportGem())
            FUN_2b4580(pUnit, static_cast<float>(nSupportAmount));
        FUN_2b4580(pUnit, static_cast<float>(nAmount));
        CDAC_ParticleManager* pPM = g_pDACParticleManager;
        pPM->ReleaseParticleIndex(pPM->CreateParticle("particles/items_fx/arcane_boots_recipient.vpcf", 1, pUnit));

        if (HasDefensiveGem()) {
            KeyValues kv("modifier_arcane_boots_armor_buff");
            kv.SetFloat("duration", flDefDuration);
            kv.SetInt("defensive_armor", nDefArmor);
            CDAC_Modifier* pExisting = FUN_298c50(pUnit->m_pModifierManager, "modifier_arcane_boots_armor_buff", GetAbilityCasterOutOfLine(this));
            CDAC_NPC* pCaster = GetAbilityCasterOutOfLine(this);
            if (pExisting)
                pExisting->FUN_2a42d0(&kv, pCaster, this);
            else
                pUnit->AddNewModifier(pCaster, this, "modifier_arcane_boots_armor_buff", &kv, false);
        }

        if (HasOffensiveGem()) {
            KeyValues kv("modifier_arcane_boots_spell_damage_buff");
            kv.SetFloat("duration", flOffDuration);
            kv.SetInt("offensive_spell_amp", nOffSpellAmp);
            CDAC_Modifier* pExisting = FUN_298c50(pUnit->m_pModifierManager, "modifier_arcane_boots_spell_damage_buff", GetAbilityCasterOutOfLine(this));
            CDAC_NPC* pCaster = GetAbilityCasterOutOfLine(this);
            if (pExisting)
                pExisting->FUN_2a42d0(&kv, pCaster, this);
            else
                pUnit->AddNewModifier(pCaster, this, "modifier_arcane_boots_spell_damage_buff", &kv, false);
        }
    }

    CDAC_ParticleManager* pPM = g_pDACParticleManager;
    pPM->ReleaseParticleIndex(pPM->CreateParticle("particles/items_fx/arcane_boots.vpcf", 1, GetAbilityCaster(this)));
}
