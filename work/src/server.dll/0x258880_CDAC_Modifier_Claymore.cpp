// src: RTTI CDAC_Modifier_Claymore (vtable server.dll:0xd5ce90; OnCreated slot 68 = 0x258050)
// src: str "attack_damage", "offensive_attack_damage", "defensive_parry_percent" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Claymore : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE; registered at +0x248 by FUN_258130
    CModifierFunctionResult GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params);

    int32_t m_nAttackDamage;          // +0x840 str "attack_damage"
    int32_t m_nOffensiveAttackDamage; // +0x844 str "offensive_attack_damage"
    int32_t m_nDefensiveParryPercent; // +0x848 str "defensive_parry_percent"
};
static_assert(offsetof(CDAC_Modifier_Claymore, m_nDefensiveParryPercent) == 0x848, "+0x848");

// server.dll:0x258880 (207 B)
CModifierFunctionResult CDAC_Modifier_Claymore::GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && HasDefensiveGem() && !params.bRangedAttack)
        return (float)-m_nDefensiveParryPercent;
    return 0.0f;
}
