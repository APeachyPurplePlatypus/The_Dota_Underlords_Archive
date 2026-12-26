// src: RTTI CDAC_Modifier_GlovesOfHaste (vtable server.dll:0xd61588; OnCreated slot 68 = 0x260cf0)
// src: str "attack_speed", "offensive_aspd" (OnCreated KeyValues keys)
// NOTE: identical code folding: the same body is CDAC_Modifier_Kaya's SPELL_AMPLIFY_PERCENTAGE_UNIQUE handler
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_GlovesOfHaste : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_260e30
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nAttackSpeed;   // +0x840 str "attack_speed"
    int32_t m_nOffensiveAspd; // +0x844 str "offensive_aspd"
};
static_assert(offsetof(CDAC_Modifier_GlovesOfHaste, m_nOffensiveAspd) == 0x844, "+0x844");

// server.dll:0x260e60 (222 B)
CModifierFunctionResult CDAC_Modifier_GlovesOfHaste::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return (float)(m_nAttackSpeed + m_nOffensiveAspd);
    return (float)m_nAttackSpeed;
}
