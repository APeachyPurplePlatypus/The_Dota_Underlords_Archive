#pragma once
// src: RTTI CDAC_Modifier_OctarineEssence (base CDAC_Modifier); value names from the strings that OnCreated (server.dll:0x27c7e0) reads
#include "dac_modifier.h"

class CDAC_Modifier_OctarineEssence : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAbilityFullyCast(const CModifierParams& params); // server.dll:0x27cb80, registered at +0x5a8 by 0x27c880

    int32_t m_nCooldownPercentage;                 // +0x840 str "cooldown_percentage"
    int32_t m_nOffensiveCooldownReductionOnAttack; // +0x844 str "offensive_cooldown_reduction_on_attack"
    int32_t m_nDefensiveShieldAmount;              // +0x848 str "defensive_shield_amount"
    int32_t m_nSupportSpellLifestealPercentage;    // +0x84c str "support_spell_lifesteal_percentage"
};
static_assert(offsetof(CDAC_Modifier_OctarineEssence, m_nDefensiveShieldAmount) == 0x848, "CDAC_Modifier_OctarineEssence::m_nDefensiveShieldAmount");
static_assert(sizeof(CDAC_Modifier_OctarineEssence) == 0x850, "CDAC_Modifier_OctarineEssence size");
