// src: RTTI CDAC_Modifier_VitalityBooster (base CDAC_Modifier; vtable server.dll:0xdb7c90);
//      str "health_bonus", "defensive_health_bonus", "offensive_bonus_damage", "support_extra_lives"
//      (OnCreated FUN_29ac90, OnRefresh FUN_29ad10)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_VitalityBooster : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus;           // +0x840 str "health_bonus"
    int32_t m_nDefensiveHealthBonus;  // +0x844 str "defensive_health_bonus"
    int32_t m_nOffensiveBonusDamage;  // +0x848 str "offensive_bonus_damage"
    int32_t m_nSupportExtraLives;     // +0x84c str "support_extra_lives" (decremented each time a lethal hit is blocked)
    CModifierFunctionResult GetModifierTotal_ConstantBlock(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_VitalityBooster, m_nSupportExtraLives) == 0x84c, "m_nSupportExtraLives");

// src: schema enum modifierfunction MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK (+0x438); registered by FUN_29ad90
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_VitalityBooster::GetModifierTotal_ConstantBlock(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasSupportGem()
        || GetModifierParent(this)->m_iHealth > params.fDamage || m_nSupportExtraLives <= 0)
        return 0.0f;
    --m_nSupportExtraLives;
    return params.fDamage;
}
