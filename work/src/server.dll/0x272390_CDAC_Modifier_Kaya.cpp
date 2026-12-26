// src: RTTI CDAC_Modifier_Kaya (base CDAC_Modifier; vtable server.dll:0xd8d678);
//      str "bonus_spell_damage", "offensive_bonus_spell_damage", "defensive_outgoing_damage_into_shell",
//      "support_bonus_debuff_duration" (OnCreated FUN_2728f0, OnRefresh FUN_272970)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Kaya : public CDAC_Modifier {
public:
    int32_t m_nBonusSpellDamage;                // +0x840 str "bonus_spell_damage"
    int32_t m_nOffensiveBonusSpellDamage;       // +0x844 str "offensive_bonus_spell_damage"
    int32_t m_nDefensiveOutgoingDamageIntoShell; // +0x848 str "defensive_outgoing_damage_into_shell"
    int32_t m_nSupportBonusDebuffDuration;      // +0x84c str "support_bonus_debuff_duration"
    float m_flDamageIntoShell;                  // +0x850 guess: accumulated by ON_TAKEDAMAGE_ALWAYS from m_nDefensiveOutgoingDamageIntoShell percent of the damage
    CModifierFunctionResult GetModifierStatusResistanceCaster(const CModifierParams& params);
    CModifierFunctionResult FUN_272480(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Kaya, m_flDamageIntoShell) == 0x850, "m_flDamageIntoShell");
static_assert(offsetof(CDAC_Modifier_Kaya, m_nSupportBonusDebuffDuration) == 0x84c, "m_nSupportBonusDebuffDuration");

// src: schema enum modifierfunction MODIFIER_PROPERTY_STATUS_RESISTANCE_CASTER (+0x270); registered by FUN_2729f0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Kaya::GetModifierStatusResistanceCaster(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasSupportGem())
        return -m_nSupportBonusDebuffDuration;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_TAKEDAMAGE_ALWAYS (+0x7e0); registered by FUN_2729f0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Kaya::FUN_272480(const CModifierParams& params)
{
    if (HasDefensiveGem() && ToDACNPC(EntityFromHandle(params.hattacker)) == GetModifierParent(this) && params.nDamageType == 2) {
        if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
            return 0.0f;
        m_flDamageIntoShell += m_nDefensiveOutgoingDamageIntoShell * params.fDamage * 0.01f;
        return 0.0f;
    }
    return 0.0f;
}
