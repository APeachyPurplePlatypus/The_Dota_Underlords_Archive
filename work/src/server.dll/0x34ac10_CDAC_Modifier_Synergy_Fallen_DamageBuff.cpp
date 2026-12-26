// src: RTTI CDAC_Modifier_Synergy_Fallen_DamageBuff (base CDAC_Modifier; vtable server.dll:0xdc95c8);
//      str "bonus_damage_pct" (OnCreated FUN_34ab90, OnRefresh FUN_34abd0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Synergy_Fallen_DamageBuff : public CDAC_Modifier {
public:
    int32_t m_nBonusDamagePct;   // +0x840 str "bonus_damage_pct"
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Fallen_DamageBuff, m_nBonusDamagePct) == 0x840, "m_nBonusDamagePct");

// src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE (+0x1d8); registered by FUN_34ac60
//      (vtable slot 75); identical code folded with MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE (37, +0x1f0) of the same class
CModifierFunctionResult CDAC_Modifier_Synergy_Fallen_DamageBuff::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    return GetStackCount() * m_nBonusDamagePct;
}
