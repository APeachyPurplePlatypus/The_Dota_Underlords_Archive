// src: RTTI CDAC_Modifier_Claymore (base CDAC_Modifier; vtable server.dll:0xd5ce90; OnCreated slot 68 = FUN_258050)
// src: str "attack_damage", "offensive_attack_damage", "defensive_parry_percent" (OnCreated KeyValues keys)
// (work/cal/w215/modifier_events_draft.h; base CDAC_Modifier stands for CDAC_Modifier).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Claymore : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage;          // +0x840 str "attack_damage"
    int32_t m_nOffensiveAttackDamage; // +0x844 str "offensive_attack_damage"
    int32_t m_nDefensiveParryPercent; // +0x848 str "defensive_parry_percent"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Claymore, m_nDefensiveParryPercent) == 0x848, "m_nDefensiveParryPercent");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_258130 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Claymore::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->IsItem() && HasOffensiveGem())
        return (float)(m_nAttackDamage + m_nOffensiveAttackDamage);
    return (float)m_nAttackDamage;
}
