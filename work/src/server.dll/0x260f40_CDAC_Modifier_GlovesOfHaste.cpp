// src: RTTI CDAC_Modifier_GlovesOfHaste (base CDAC_Modifier; vtable server.dll:0xd61588);
//      str "attack_speed", "offensive_aspd", "support_mana_percent", "defensive_ministun_attacks",
//      "defensive_ministun_duration" (OnCreated FUN_260cf0, OnRefresh FUN_260d90)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_GlovesOfHaste : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed;         // +0x840 str "attack_speed"
    int32_t m_nOffensiveAspd;       // +0x844 str "offensive_aspd"
    int32_t m_nSupportManaPercent;  // +0x848 str "support_mana_percent"
    CModifierFunctionResult FUN_260f40(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_GlovesOfHaste, m_nSupportManaPercent) == 0x848, "m_nSupportManaPercent");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MP_FROM_DAMAGE_OUTGOING_AMPLIFY_PERCENTAGE (+0x228); registered by FUN_260e30
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_GlovesOfHaste::FUN_260f40(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasSupportGem())
        return m_nSupportManaPercent;
    return 0.0f;
}
