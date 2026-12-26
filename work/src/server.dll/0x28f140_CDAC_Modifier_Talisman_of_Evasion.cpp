// src: RTTI CDAC_Modifier_Talisman_of_Evasion (base CDAC_Modifier; vtable server.dll:0xda0178);
//      str "evasion_pct", "defensive_evasion_pct", "offensive_chance_to_counter", "support_bonus_mana"
//      (OnCreated FUN_28ff80, OnRefresh FUN_290000)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Talisman_of_Evasion : public CDAC_Modifier {
public:
    int32_t m_nEvasionPct;              // +0x840 str "evasion_pct"
    int32_t m_nDefensiveEvasionPct;     // +0x844 str "defensive_evasion_pct"
    int32_t m_nOffensiveChanceToCounter; // +0x848 str "offensive_chance_to_counter"
    int32_t m_nSupportBonusMana;        // +0x84c str "support_bonus_mana"
    CModifierFunctionResult FUN_28f140(const CModifierParams& params);
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Talisman_of_Evasion, m_nSupportBonusMana) == 0x84c, "m_nSupportBonusMana");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_MANA_GAINED_WHEN_DAMAGED (+0x620); registered by FUN_290080
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Talisman_of_Evasion::FUN_28f140(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasSupportGem())
        return m_nSupportBonusMana;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT (+0x260); registered by FUN_290080
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Talisman_of_Evasion::GetModifierEvasion_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)
        || HasModifierState(GetModifierParent(this), MODIFIER_STATE_ROOTED)
        || HasModifierState(GetModifierParent(this), MODIFIER_STATE_BLIND)
        || HasModifierState(GetModifierParent(this), MODIFIER_STATE_HEXED)
        || HasModifierState(GetModifierParent(this), MODIFIER_STATE_STUNNED))
        return 0.0f;
    if (HasDefensiveGem())
        return m_nEvasionPct + m_nDefensiveEvasionPct;
    return m_nEvasionPct;
}
