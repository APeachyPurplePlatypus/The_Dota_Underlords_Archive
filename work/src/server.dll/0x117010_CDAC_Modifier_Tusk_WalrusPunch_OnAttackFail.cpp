// src: RTTI CDAC_Modifier_Tusk_WalrusPunch (base CDAC_Modifier; vtable server.dll:0xcaa6e0);
//      str "air_time", "slow_duration", "move_slow", "attack_slow", "critical_damage" (OnCreated FUN_1160c0)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Tusk_WalrusPunch : public CDAC_Modifier {
public:
    float m_flAirTime;         // +0x840 str "air_time"
    float m_flSlowDuration;    // +0x844 str "slow_duration"
    int32_t m_nMoveSlow;       // +0x848 str "move_slow"
    int32_t m_nAttackSlow;     // +0x84c str "attack_slow"
    int32_t m_nCriticalDamage; // +0x850 str "critical_damage"
    CBaseHandle m_hPunchTarget; // +0x854 guess: ref handle of the unit attacked while the punch is up (ON_ATTACK FUN_116620)
    bool m_bPunchActive;       // +0x858 guess: punch armed for the current attack (set in ON_ATTACK_RECORD FUN_116160, tested by
                               //        ON_ATTACK / PROCATTACK_BONUS_DAMAGE_PHYSICAL, which adds "modifier_tusk_walrus_punch_air_time")
    CModifierFunctionResult OnAttackFail(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Tusk_WalrusPunch, m_hPunchTarget) == 0x854, "m_hPunchTarget");
static_assert(offsetof(CDAC_Modifier_Tusk_WalrusPunch, m_bPunchActive) == 0x858, "m_bPunchActive");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_FAIL (+0x590); registered by FUN_115f10 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Tusk_WalrusPunch::OnAttackFail(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (m_bPunchActive && pAttacker && pTarget) {
        CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hattacker));
        if (pUnit && pUnit == GetModifierParent(this) && pAttacker != pTarget)
            m_bPunchActive = false;
    }
    return 0.0f;
}
