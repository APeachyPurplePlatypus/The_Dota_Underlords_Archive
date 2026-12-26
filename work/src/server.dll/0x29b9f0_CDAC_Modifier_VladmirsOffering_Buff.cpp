// src: RTTI CDAC_Modifier_VladmirsOffering_Buff (vtable server.dll:0xdb1590; OnCreated slot 68 = 0x29b4c0)
// src: str "defensive_armor", "offensive_damage", "support_lifesteal", "damage", "armor" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_VladmirsOffering_Buff : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_29b690
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    int32_t m_nDefensiveArmor;   // +0x840 str "defensive_armor"
    int32_t m_nOffensiveDamage;  // +0x844 str "offensive_damage"
    int32_t m_nSupportLifesteal; // +0x848 str "support_lifesteal"
    int32_t m_nDamage;           // +0x84c str "damage"
    int32_t m_nArmor;            // +0x850 str "armor"
};
static_assert(offsetof(CDAC_Modifier_VladmirsOffering_Buff, m_nArmor) == 0x850, "+0x850");

// server.dll:0x29b9f0 (222 B)
CModifierFunctionResult CDAC_Modifier_VladmirsOffering_Buff::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return (float)(m_nArmor + m_nDefensiveArmor);
    return (float)m_nArmor;
}
