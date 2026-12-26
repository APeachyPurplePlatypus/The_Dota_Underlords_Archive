// src: RTTI CDAC_Modifier_OrbOfVenom_Dot (base CDAC_Modifier; vtable server.dll:0xd8d098);
//      str "dot_damage", "defensive_wound", "defensive_aspdslow" (OnCreated FUN_27e240, OnRefresh FUN_27e2f0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_OrbOfVenom_Dot : public CDAC_Modifier {
public:
    int32_t m_nDotDamage;          // +0x840 str "dot_damage"
    int32_t m_nDefensiveWound;     // +0x844 str "defensive_wound"
    CModifierFunctionResult GetModifierHPRegenAmplify_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_OrbOfVenom_Dot, m_nDefensiveWound) == 0x844, "m_nDefensiveWound");

// src: schema enum modifierfunction MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE (+0x208); registered by FUN_27e160
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_OrbOfVenom_Dot::GetModifierHPRegenAmplify_Percentage(const CModifierParams& params)
{
    if (HasDefensiveGem())
        return -m_nDefensiveWound;
    return 0.0f;
}
