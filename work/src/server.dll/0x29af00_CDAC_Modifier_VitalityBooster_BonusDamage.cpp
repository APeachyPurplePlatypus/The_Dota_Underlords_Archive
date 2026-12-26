// src: RTTI CDAC_Modifier_VitalityBooster (base CDAC_Modifier; vtable server.dll:0xdb7c90);
//      str "health_bonus", "defensive_health_bonus", "offensive_bonus_damage", "support_extra_lives"
//      (OnCreated server.dll:0x29ac90, OnRefresh server.dll:0x29ad10)
// Same class as work/src/server.dll/0x29adc0_CDAC_Modifier_VitalityBooster.cpp (its TOTAL_CONSTANT_BLOCK handler).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_VitalityBooster : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus;           // +0x840 str "health_bonus"
    int32_t m_nDefensiveHealthBonus;  // +0x844 str "defensive_health_bonus"
    int32_t m_nOffensiveBonusDamage;  // +0x848 str "offensive_bonus_damage"
    int32_t m_nSupportExtraLives;     // +0x84c str "support_extra_lives"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_VitalityBooster, m_nSupportExtraLives) == 0x84c, "m_nSupportExtraLives");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_29ad90
CModifierFunctionResult CDAC_Modifier_VitalityBooster::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasOffensiveGem())
        return 0.0f;
    return (float)m_nOffensiveBonusDamage * (float)GetModifierParent(this)->GetMaxHealth() * 0.01f;
}
