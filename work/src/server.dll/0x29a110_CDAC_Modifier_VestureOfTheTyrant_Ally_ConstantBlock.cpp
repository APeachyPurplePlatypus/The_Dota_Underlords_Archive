// src: RTTI CDAC_Modifier_VestureOfTheTyrant_Ally (base CDAC_Modifier);
//      str "ally_zombie_range", "ally_zombie_duration" (OnCreated server.dll:0x29a050), "modifier_vesture_of_the_tyrant",
//      "modifier_vesture_zombie_never_die", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_VestureOfTheTyrant_Ally : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierTotal_ConstantBlock(const CModifierParams& params);

    int32_t m_nAllyZombieRange;       // +0x840 str "ally_zombie_range"
    float m_flAllyZombieDuration;     // +0x844 str "ally_zombie_duration"
};
static_assert(offsetof(CDAC_Modifier_VestureOfTheTyrant_Ally, m_flAllyZombieDuration) == 0x844, "m_flAllyZombieDuration");

// src: schema enum modifierfunction MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK (+0x430)
// server.dll:0x29a110 (1155 B)
CModifierFunctionResult CDAC_Modifier_VestureOfTheTyrant_Ally::GetModifierTotal_ConstantBlock(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (GetModifierParent(this)->m_pModifierManager->FindModifierByName("modifier_vesture_of_the_tyrant", nullptr))
        return 0.0f;
    if (GetModifierParent(this)->m_pModifierManager->FindModifierByName("modifier_vesture_zombie_never_die", nullptr))
        return 0.0f;
    if ((float)GetModifierParent(this)->m_iHealth > params.fDamage)
        return 0.0f;
    KeyValues kv("modifier_vesture_zombie_never_die");
    kv.SetInt("duration", (int)m_flAllyZombieDuration);
    GetModifierParent(this)->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_vesture_zombie_never_die", &kv, false);
    return params.fDamage - (float)GetModifierParent(this)->m_iHealth + 1.0f;
}
