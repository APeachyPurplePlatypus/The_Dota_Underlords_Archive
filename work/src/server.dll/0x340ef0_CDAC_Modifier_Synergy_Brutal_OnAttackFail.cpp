// src: RTTI CDAC_Modifier_Synergy_Brutal (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xddb378);
//      str "synergy_keyword", "debuff_duration", "damage_reduction", "initial_damage" (OnCreated FUN_340cb0)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Brutal : public CDAC_Modifier_Synergy {
public:
    CUtlVector<float> m_vecDebuffDuration;     // +0x850 str "debuff_duration" (per synergy level, float parser FUN_20f080)
    CUtlVector<int32_t> m_vecDamageReduction;  // +0x868 str "damage_reduction" (int parser FUN_20f210)
    CUtlVector<int32_t> m_vecInitialDamage;    // +0x880 str "initial_damage"
    bool m_bAttackInProgress;                  // +0x898 guess: set on ON_ATTACK_START, cleared on ON_ATTACK_FAIL, false in OnCreated
    CModifierFunctionResult OnAttackFail(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Brutal, m_bAttackInProgress) == 0x898, "m_bAttackInProgress");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_FAIL (+0x590); registered by FUN_340dd0 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Brutal::OnAttackFail(const CModifierParams& params)
{
    if (GetModifierParent(this) != EntityFromHandle(params.hattacker))
        return 0.0f;
    m_bAttackInProgress = false;
    return 0.0f;
}
