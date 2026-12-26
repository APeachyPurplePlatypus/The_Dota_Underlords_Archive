// src: RTTI CDAC_Modifier_Skadi (vtable server.dll:0xd9ece8; OnCreated slot 68 = 0x28be00)
// src: str "bonus_health", "cold_duration_melee", "cold_duration_ranged", "cold_movement_speed", "cold_attack_speed", "offensive_attack_speed_steal" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Skadi : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_28c000
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nBonusHealth;               // +0x840 str "bonus_health"
    float m_flColdDurationMelee;          // +0x844 str "cold_duration_melee"
    float m_flColdDurationRanged;         // +0x848 str "cold_duration_ranged"
    int32_t m_nColdMovementSpeed;         // +0x84c str "cold_movement_speed"
    int32_t m_nColdAttackSpeed;           // +0x850 str "cold_attack_speed"
    int32_t m_nOffensiveAttackSpeedSteal; // +0x854 str "offensive_attack_speed_steal"
};
static_assert(offsetof(CDAC_Modifier_Skadi, m_nOffensiveAttackSpeedSteal) == 0x854, "+0x854");

// server.dll:0x28c050 (190 B)
CModifierFunctionResult CDAC_Modifier_Skadi::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    return HasOffensiveGem() ? m_nOffensiveAttackSpeedSteal : 0;
}
