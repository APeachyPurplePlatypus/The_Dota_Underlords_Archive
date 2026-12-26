// src: RTTI CDAC_Modifier_Butterfly (base CDAC_Modifier; vtable server.dll:0xd4cbd0);
//      str "attack_damage", "attack_speed", "evasion", "offensive_attack_damage", "offensive_attack_speed",
//      "defensive_evasion", "support_mana_gain_on_evade" (OnCreated FUN_2350a0, OnRefresh FUN_235170)
// CDAC_Ability::IsItem (slot 214) is the frozen server_entities.h declaration.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Butterfly : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage;             // +0x840 str "attack_damage"
    int32_t m_nAttackSpeed;              // +0x844 str "attack_speed"
    int32_t m_nEvasion;                  // +0x848 str "evasion"
    int32_t m_nOffensiveAttackDamage;    // +0x84c str "offensive_attack_damage"
    int32_t m_nOffensiveAttackSpeed;     // +0x850 str "offensive_attack_speed"
    int32_t m_nDefensiveEvasion;         // +0x854 str "defensive_evasion"
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Butterfly, m_nEvasion) == 0x848, "m_nEvasion");
static_assert(offsetof(CDAC_Modifier_Butterfly, m_nDefensiveEvasion) == 0x854, "m_nDefensiveEvasion");

// src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT (+0x260); registered by FUN_235240 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Butterfly::GetModifierEvasion_Constant(const CModifierParams& params)
{
// BODY-BEGIN
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->IsItem() && HasDefensiveGem())
        return m_nEvasion + m_nDefensiveEvasion;
    return m_nEvasion;
// BODY-END
}
