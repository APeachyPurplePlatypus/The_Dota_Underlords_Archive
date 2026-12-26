// src: RTTI CDAC_Modifier_Slark_EssenceShiftDeBuff (base CDAC_Modifier; vtable server.dll:0xc9f640);
//      str "stolen_aspd", "stolen_dmg" (OnCreated FUN_d2230, OnRefresh FUN_d2290)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Slark_EssenceShiftDeBuff : public CDAC_Modifier {
public:
    float m_flStolenAspd;   // +0x840 str "stolen_aspd"
    int32_t m_nStolenDmg;   // +0x844 str "stolen_dmg"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Slark_EssenceShiftDeBuff, m_nStolenDmg) == 0x844, "m_nStolenDmg");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_d2380
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Slark_EssenceShiftDeBuff::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    return -(GetStackCount() * m_nStolenDmg);
}
