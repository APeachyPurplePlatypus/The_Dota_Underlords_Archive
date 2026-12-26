// src: RTTI CDAC_Modifier_Radiance (vtable server.dll:0xd9c990; OnCreated slot 68 = 0x284060)
// src: str "attack_damage_over_time", "attack_damage_aoe", "offensive_bonus_damage" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Radiance : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE; registered at +0xc8 by FUN_2841d0
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);

    int32_t m_nAttackDamageOverTime; // +0x840 str "attack_damage_over_time"
    int32_t m_nAttackDamageAoe;      // +0x844 str "attack_damage_aoe"
    int32_t m_nOffensiveBonusDamage; // +0x848 str "offensive_bonus_damage"
};
static_assert(offsetof(CDAC_Modifier_Radiance, m_nOffensiveBonusDamage) == 0x848, "+0x848");

// server.dll:0x283f60 (227 B)
CModifierFunctionResult CDAC_Modifier_Radiance::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return (float)m_nOffensiveBonusDamage;
    return 0.0f;
}
