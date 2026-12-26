// src: RTTI CDAC_Modifier_Desolator (vtable server.dll:0xd5dd40; OnCreated slot 68 = 0x25b240)
// src: str "debuff_duration", "target_armor", "offensive_target_armor", "defensive_armor" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Desolator : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_25b3b0
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    int32_t m_nDebuffDuration;       // +0x840 str "debuff_duration"
    int32_t m_nTargetArmor;          // +0x844 str "target_armor"
    int32_t m_nOffensiveTargetArmor; // +0x848 str "offensive_target_armor"
    int32_t m_nDefensiveArmor;       // +0x84c str "defensive_armor"
};
static_assert(offsetof(CDAC_Modifier_Desolator, m_nDefensiveArmor) == 0x84c, "+0x84c");

// server.dll:0x25b3d0 (227 B)
CModifierFunctionResult CDAC_Modifier_Desolator::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!HasDefensiveGem())
        return 0.0f;
    return (float)m_nDefensiveArmor;
}
