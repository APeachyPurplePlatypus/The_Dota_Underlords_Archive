// src: RTTI CDAC_Modifier_Butterfly (base CDAC_Modifier; vtable server.dll:0xd4cbd0);
//      str "attack_damage", "attack_speed", "evasion", "offensive_attack_damage", "offensive_attack_speed",
//      "defensive_evasion", "support_mana_gain_on_evade" (OnCreated FUN_2350a0, OnRefresh FUN_235170)
// are provisional (work/cal/w215/modifier_events_draft.h; base CDAC_Modifier stands for CDAC_Modifier).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Butterfly : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage;             // +0x840 str "attack_damage"
    int32_t m_nAttackSpeed;              // +0x844 str "attack_speed"
    int32_t m_nEvasion;                  // +0x848 str "evasion"
    int32_t m_nOffensiveAttackDamage;    // +0x84c str "offensive_attack_damage"
    int32_t m_nOffensiveAttackSpeed;     // +0x850 str "offensive_attack_speed"
    int32_t m_nDefensiveEvasion;         // +0x854 str "defensive_evasion"
    int32_t m_nSupportManaGainOnEvade;   // +0x858 str "support_mana_gain_on_evade"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Butterfly, m_nSupportManaGainOnEvade) == 0x858, "m_nSupportManaGainOnEvade");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_235240 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Butterfly::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->IsItem() && HasOffensiveGem())
        return (float)(m_nAttackDamage + m_nOffensiveAttackDamage);
    return (float)m_nAttackDamage;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_235240 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Butterfly::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->IsItem() && HasOffensiveGem())
        return (float)(m_nAttackSpeed + m_nOffensiveAttackSpeed);
    return (float)m_nAttackSpeed;
}
