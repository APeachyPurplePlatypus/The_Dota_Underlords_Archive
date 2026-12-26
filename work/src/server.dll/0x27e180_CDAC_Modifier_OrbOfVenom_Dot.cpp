// src: RTTI CDAC_Modifier_OrbOfVenom_Dot (vtable server.dll:0xd8d098; OnCreated slot 68 = 0x27e240)
// src: str "dot_damage", "defensive_wound", "defensive_aspdslow" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_OrbOfVenom_Dot : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_27e160
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nDotDamage;         // +0x840 str "dot_damage"
    int32_t m_nDefensiveWound;    // +0x844 str "defensive_wound"
    int32_t m_nDefensiveAspdslow; // +0x848 str "defensive_aspdslow"
};
static_assert(offsetof(CDAC_Modifier_OrbOfVenom_Dot, m_nDefensiveAspdslow) == 0x848, "+0x848");

// server.dll:0x27e180 (92 B)
CModifierFunctionResult CDAC_Modifier_OrbOfVenom_Dot::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasDefensiveGem())
        return (float)-m_nDefensiveAspdslow;
    return 0.0f;
}
