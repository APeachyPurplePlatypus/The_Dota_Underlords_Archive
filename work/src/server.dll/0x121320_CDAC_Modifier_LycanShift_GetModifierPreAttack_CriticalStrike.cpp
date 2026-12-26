// src: RTTI CDAC_Modifier_LycanShift (base CDAC_Modifier; vtable server.dll:0xcac460);
//      str "hp_percent", "speed", "crit_chance", "crit_bonus" (OnCreated FUN_121010)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_LycanShift : public CDAC_Modifier {
public:
    int32_t m_nHpPercent;  // +0x840 str "hp_percent"
    int32_t m_nSpeed;      // +0x844 str "speed"
    int32_t m_nCritChance; // +0x848 str "crit_chance"
    int32_t m_nCritBonus;  // +0x84c str "crit_bonus"
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_LycanShift, m_nCritBonus) == 0x84c, "m_nCritBonus");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE (+0x400); registered by FUN_1212f0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_LycanShift::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (RollPercentage(m_nCritChance))
        return (float)m_nCritBonus;
    return 0.0f;
}
