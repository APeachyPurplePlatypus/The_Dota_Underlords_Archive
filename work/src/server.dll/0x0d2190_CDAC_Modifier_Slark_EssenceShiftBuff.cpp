// src: RTTI CDAC_Modifier_Slark_EssenceShiftBuff (vtable server.dll:0xc9f930; OnCreated slot 68 = 0xd2230)
// src: str "stolen_aspd", "stolen_dmg" (OnCreated KeyValues keys)
// NOTE: sibling handler 0x0d21e0 (PREATTACK_BONUS_DAMAGE) is drafted by w215 in its own TU
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Slark_EssenceShiftBuff : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_d22f0
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    float m_flStolenAspd; // +0x840 str "stolen_aspd"
    int32_t m_nStolenDmg; // +0x844 str "stolen_dmg"
};
static_assert(offsetof(CDAC_Modifier_Slark_EssenceShiftBuff, m_nStolenDmg) == 0x844, "+0x844");

// server.dll:0xd2190 (73 B)
CModifierFunctionResult CDAC_Modifier_Slark_EssenceShiftBuff::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    return GetStackCount() * m_flStolenAspd;
}
