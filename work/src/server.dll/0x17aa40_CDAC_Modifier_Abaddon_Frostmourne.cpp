// src: RTTI CDAC_Modifier_Abaddon_Frostmourne (base CDAC_Modifier; vtable server.dll:0xcc8870);
//      str "attack_speed", "min_stacks", "silence_duration" (OnCreated FUN_17a9a0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Abaddon_Frostmourne : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed;  // +0x840 str "attack_speed"
    int32_t m_nMinStacks;    // +0x844 str "min_stacks"
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Abaddon_Frostmourne, m_nMinStacks) == 0x844, "m_nMinStacks");

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_17aa20
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Abaddon_Frostmourne::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || GetStackCount() < m_nMinStacks)
        return 0.0f;
    return m_nAttackSpeed;
}
