// src: schema (work/schemas/server.dll.json: CDAC_Modifier);
//      verified against server.dll:0x2a3870 (6ch 182 B) via /GL + /LTCG.
// Canonical recipe: 14.29.30037 --profile valve -- /GL /fp:fast /Iwork/include.

#include "source2/game_modifier_timer_p27.h"

// CDAC_Modifier::SetDuration (vtable 0xdba700 slot 74; server.dll:0x2a3870, 6ch 182 B)
void CDAC_Modifier::SetDuration(float flDuration, bool bInformClient) {
    m_flDuration = flDuration;
    if (flDuration != -1.0f) {
        m_flDieTime = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + flDuration;
    } else {
        m_flDieTime = FLT_MAX;
    }
    if (bInformClient && ShouldReplicateToClient()) {
        NotifyModifierDurationChanged(g_pModifierGameRules, this);
    }
}
