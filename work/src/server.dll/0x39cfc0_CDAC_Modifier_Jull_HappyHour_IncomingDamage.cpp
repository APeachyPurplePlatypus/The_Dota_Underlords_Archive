// src: RTTI CDAC_Modifier_Jull_HappyHour (class: work/include/source2/server_dac_modifier_jull_happyhour.h);
//      str "damage_distributed_pct", "damage_suppression_duration" (OnCreated FUN_39c6c0)
// Analysis of the discarded time read: work/notes/server.dll-0x39cfc0.md
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_dac_modifier_jull_happyhour.h"
#include "include/dac_modifier_events.h"

// src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE (+0x240); registered by FUN_39cc50 (vtable slot 75)
// server.dll:0x39cfc0 (115 B)
CModifierFunctionResult CDAC_Modifier_Jull_HappyHour::GetModifierIncomingDamage_Percentage(const CModifierParams& params)
{
    bool bCannotDefer = (params.nDamageflags & DAC_DAMAGE_FLAG_CANNOT_DEFER) != 0;
    int nIncomingPct = 0;
    if (!bCannotDefer)
        nIncomingPct = m_nDamageDistributedPct - 100;
    // guess: the shipped handler evaluates the game time here and discards it. m_flDamageSuppressionEndTime
    // (OnCreated: curtime + "damage_suppression_duration") is written and never read by any function of the class, so
    // the read is taken to be the test of the suppression window, whose consequence is absent from this build.
    // Written as a comparison whose result is unused (the project linter forbids an empty if-body); the bytes are the
    // same as for a plain unused read of the time.
    bool bInSuppressionWindow = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) < m_flDamageSuppressionEndTime;
    (void)bInSuppressionWindow;
    return nIncomingPct;
}
