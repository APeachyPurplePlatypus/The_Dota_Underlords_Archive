// src: RTTI CDAC_Modifier_MaskOfMadness (base CDAC_Modifier; vtable server.dll:0xd8b908);
//      str "lifesteal_percentage", "attack_speed", "offensive_aspd", "defensive_lifesteal" (OnCreated FUN_2781b0, OnRefresh FUN_278420)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_MaskOfMadness : public CDAC_Modifier {
public:
    int32_t m_nLifestealPercentage;   // +0x840 str "lifesteal_percentage"
    int32_t m_nAttackSpeed;           // +0x844 str "attack_speed"
    int32_t m_nOffensiveAspd;         // +0x848 str "offensive_aspd"
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_MaskOfMadness, m_nAttackSpeed) == 0x844, "m_nAttackSpeed");
static_assert(offsetof(CDAC_Modifier_MaskOfMadness, m_nOffensiveAspd) == 0x848, "m_nOffensiveAspd");

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_2784a0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_MaskOfMadness::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return m_nOffensiveAspd + m_nAttackSpeed;
    return m_nAttackSpeed;
}
