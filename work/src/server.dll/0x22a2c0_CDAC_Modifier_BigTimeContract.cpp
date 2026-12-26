// src: RTTI CDAC_Modifier_BigTimeContract (base CDAC_Modifier; vtable server.dll:0xd40480);
//      str "defensive_health_bonus", "offensive_damage", "synergy_priority", "add_synergy_on_equip" (OnCreated FUN_22a100)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BigTimeContract : public CDAC_Modifier {
public:
    int32_t m_nDefensiveHealthBonus;  // +0x840 str "defensive_health_bonus"
    int32_t m_nOffensiveDamage;       // +0x844 str "offensive_damage"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BigTimeContract, m_nOffensiveDamage) == 0x844, "m_nOffensiveDamage");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_22a1a0
//      (vtable slot 75); identical code folded with CDAC_Modifier_Satanic_LifeSteal ("attack_damage" at +0x844)
CModifierFunctionResult CDAC_Modifier_BigTimeContract::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return m_nOffensiveDamage;
    return 0.0f;
}
