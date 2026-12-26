// src: server.dll DAC Modifiers & Abilities Wave 3 (3 non-LTCG funcs = 1,084 B):
//      0x350bc0 CDAC_Modifier_DontSufferAlone::OnTakeDamage (377 B)
//      0x0f9c00 CDAC_Modifier_Puck_PhaseShift_Shifted::OnCreated (361 B, slot 68)
//      0x224260 CDAC_Item_ArcaneBoots::CheckCastCondition (346 B, slot 236)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/src/server.dll/include
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_gamemodes.h"

// ---- 1. server.dll:0x350bc0 (377 B) ----
class CDAC_Modifier_DontSufferAlone : public CDAC_Modifier {
public:
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params); // src: server.dll:0x350bc0 (377 B)

    bool m_bTriggered; // +0x840 guess: name
    int32_t m_nRange;  // +0x844 str "range" (from OnCreated 0x350b90)
};
static_assert(offsetof(CDAC_Modifier_DontSufferAlone, m_bTriggered) == 0x840, "m_bTriggered");
static_assert(offsetof(CDAC_Modifier_DontSufferAlone, m_nRange) == 0x844, "m_nRange");

CModifierFunctionResult CDAC_Modifier_DontSufferAlone::OnTakeDamage(const CModifierParams& params)
{
    m_bTriggered = true;
    CBaseEntity* pInflictor = EntityFromHandle(params.inflictor);
    CDAC_Ability* pAbility = pInflictor ? dynamic_cast<CDAC_Ability*>(pInflictor) : nullptr;
    FUN_2b65f0(ToDACNPC(EntityFromHandle(params.hattacker)), GetModifierParent(this), pAbility,
               params.fDamage, DAMAGE_TYPE_PURE, 0x1030, 0);
    return 0.0f;
}

// ---- 2. server.dll:0x0f9c00 (361 B) ----
class CDAC_Modifier_Puck_PhaseShift_Shifted : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x0f9c00 (361 B, slot 68)
};

void CDAC_Modifier_Puck_PhaseShift_Shifted::OnCreated(KeyValues* pKV)
{
    (void)pKV;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    DAC_Purge(GetModifierParent(this), pAbility, DAC_PURGE_DEBUFFS);
}

// ---- 3. server.dll:0x224260 (346 B) ----
class CDAC_Item_ArcaneBoots : public CDAC_Ability {
public:
    bool CheckCastCondition() override; // src: server.dll:0x224260 (346 B, slot 236)

    CUtlVector<int32_t> m_vecManaAmount;   // +0x538 guess: name
    CUtlVector<int32_t> m_vecRadius;       // +0x550 guess: name
    CUtlVector<int32_t> m_vecBonusArmor;   // +0x568 guess: name
    CUtlVector<float> m_vecCooldown;       // +0x580 guess: name
    int32_t m_nItemID;                     // +0x598 guess: name
    int32_t m_nReserved59c;                // +0x59c guess: name
    uint64_t m_nReserved5a0;               // +0x5a0 guess: name
    CUtlVector<int32_t> m_vecManaThreshold; // +0x5a8 guess: name
};
static_assert(offsetof(CDAC_Item_ArcaneBoots, m_vecManaThreshold) == 0x5a8, "m_vecManaThreshold");

bool CDAC_Item_ArcaneBoots::CheckCastCondition()
{
    int32_t nManaThreshold = GetLevelSpecialValue(m_vecManaThreshold, m_iLevel);
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (static_cast<int32_t>(pCaster->m_flMana * 100.0f / pCaster->m_flMaxMana) >= nManaThreshold)
        return true;

    CDAC_NPC* pCaster2 = GetAbilityCaster(this);
    if (g_pGameRules) {
        const DACUnitDef* pDef = g_pDACGameManager->FindUnitDefinition(pCaster2->m_nUnitID);
        if (pDef && pDef->m_bIsUnderlord)
            return true;
    }
    return false;
}
