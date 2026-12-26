// src: RTTI CDAC_Modifier_BattleFury (base CDAC_Modifier; vtable server.dll:0xd40770);
//      str "cleave_damage_pct", "attack_damage", "offensive_attack_damage", "defensive_health_regen", "support_bonus_radius"
//      (OnCreated FUN_229630, OnRefresh FUN_2296d0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BattleFury : public CDAC_Modifier {
public:
    int32_t m_nCleaveDamagePct;         // +0x840 str "cleave_damage_pct"
    int32_t m_nAttackDamage;            // +0x844 str "attack_damage"
    int32_t m_nOffensiveAttackDamage;   // +0x848 str "offensive_attack_damage"
    int32_t m_nDefensiveHealthRegen;    // +0x84c str "defensive_health_regen"
    CModifierFunctionResult GetModifierConstantHealthRegen(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BattleFury, m_nDefensiveHealthRegen) == 0x84c, "m_nDefensiveHealthRegen");

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT (+0x358); registered by FUN_229770
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_BattleFury::GetModifierConstantHealthRegen(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return m_nDefensiveHealthRegen;
    return 0.0f;
}
