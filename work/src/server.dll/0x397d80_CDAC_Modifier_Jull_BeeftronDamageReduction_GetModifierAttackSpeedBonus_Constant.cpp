// src: RTTI CDAC_Modifier_Jull_BeeftronDamageReduction (vtable server.dll:0xe05c50; OnCreated slot 68 = 0x397420)
// src: str "damage_reduction_pct", "heal_pct", "attack_speed", "life_steal_pct" (OnCreated KeyValues keys),
//      "jull_talent_08" (talent tested here)
// Lookups: read-once form (LookupModifierCaster / LookupModifierParent, include/dac_modifier_events.h).
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Jull_BeeftronDamageReduction : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_3974a0
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nDamageReductionPct; // +0x840 str "damage_reduction_pct"
    int32_t m_nHealPct;            // +0x844 str "heal_pct"
    int32_t m_nAttackSpeed;        // +0x848 str "attack_speed"
    int32_t m_nLifeStealPct;       // +0x84c str "life_steal_pct"
};
static_assert(offsetof(CDAC_Modifier_Jull_BeeftronDamageReduction, m_nAttackSpeed) == 0x848, "+0x848");

// server.dll:0x397d80 (310 B): the attack speed bonus needs the caster's player to own talent "jull_talent_08".
CModifierFunctionResult CDAC_Modifier_Jull_BeeftronDamageReduction::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (!FUN_2bfec0(LookupModifierCaster(this), "jull_talent_08"))
        return 0.0f;
    if (HasModifierState(LookupModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    return (float)m_nAttackSpeed;
}
