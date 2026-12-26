// src: RTTI CDAC_Modifier_BloodSeeker_BloodRage (base CDAC_Modifier; vtable server.dll:0xcafc60);
//      str "self_dmg_pct", "heal_pct", "attack_speed_bonus_max", "min_health_pct", "radius" (OnCreated FUN_131200)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BloodSeeker_BloodRage : public CDAC_Modifier {
public:
    int32_t m_nSelfDmgPct;          // +0x840 str "self_dmg_pct"
    int32_t m_nHealPct;             // +0x844 str "heal_pct"
    int32_t m_nAttackSpeedBonusMax; // +0x848 str "attack_speed_bonus_max"
    int32_t m_nMinHealthPct;        // +0x84c str "min_health_pct"
    int32_t m_nRadius;              // +0x850 str "radius"
    bool m_bThinkStarted;           // +0x854 guess: set with the think timers reset on the parent's first attack (this handler)
    CModifierFunctionResult OnAttackStart(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BloodSeeker_BloodRage, m_bThinkStarted) == 0x854, "m_bThinkStarted");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_START (+0x558); registered by FUN_1312a0 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_BloodSeeker_BloodRage::OnAttackStart(const CModifierParams& params)
{
    if (!m_bThinkStarted && EntityFromHandle(params.hattacker) == GetModifierParent(this)) {
        m_flThinkInterval = 0.0f;
        m_flThinkTimeAccumulator = 0.0f;
        m_bThinkStarted = true;
    }
    return 0.0f;
}
