// src: RTTI CDAC_Modifier_BloodSeeker_BloodRage (base CDAC_Modifier; vtable server.dll:0xcafc60);
//      str "self_dmg_pct", "heal_pct", "attack_speed_bonus_max", "min_health_pct", "radius" (OnCreated server.dll:0x131200)
// Same class as work/src/server.dll/0x1312d0_CDAC_Modifier_BloodSeeker_BloodRage_OnAttackStart.cpp.
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h1_dac_modifier_helpers.h"

class CDAC_Modifier_BloodSeeker_BloodRage : public CDAC_Modifier {
public:
    int32_t m_nSelfDmgPct;          // +0x840 str "self_dmg_pct"
    int32_t m_nHealPct;             // +0x844 str "heal_pct"
    int32_t m_nAttackSpeedBonusMax; // +0x848 str "attack_speed_bonus_max"
    int32_t m_nMinHealthPct;        // +0x84c str "min_health_pct"
    int32_t m_nRadius;              // +0x850 str "radius"
    bool m_bThinkStarted;           // +0x854 guess: name (set by OnAttackStart, server.dll:0x1312d0)
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BloodSeeker_BloodRage, m_bThinkStarted) == 0x854, "m_bThinkStarted");

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_1312a0
CModifierFunctionResult CDAC_Modifier_BloodSeeker_BloodRage::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)
        || !GetModifierParent(this)->GetCurrentEnemy())
        return 0.0f;
    int nHealthPct = GetHealthPercent(GetModifierParent(this)->GetCurrentEnemy());
    if (nHealthPct < m_nMinHealthPct)
        nHealthPct = m_nMinHealthPct;
    return (float)(int)RemapVal((float)nHealthPct, (float)m_nMinHealthPct, 100.0f, (float)m_nAttackSpeedBonusMax, 0.0f);
}
