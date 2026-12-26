// src: RTTI CDAC_Modifier_VladmirsOffering_Buff (base CDAC_Modifier; vtable server.dll:0xdb1590);
//      str "defensive_armor", "offensive_damage", "support_lifesteal", "damage", "armor", "lifesteal"
//      (OnCreated/OnRefresh FUN_29b4c0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_VladmirsOffering_Buff : public CDAC_Modifier {
public:
    int32_t m_nDefensiveArmor;    // +0x840 str "defensive_armor"
    int32_t m_nOffensiveDamage;   // +0x844 str "offensive_damage"
    int32_t m_nSupportLifesteal;  // +0x848 str "support_lifesteal"
    int32_t m_nDamage;            // +0x84c str "damage"
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_VladmirsOffering_Buff, m_nDamage) == 0x84c, "m_nDamage");

// src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE (+0x1d8); registered by FUN_29b690
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_VladmirsOffering_Buff::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return m_nDamage + m_nOffensiveDamage;
    return m_nDamage;
}
