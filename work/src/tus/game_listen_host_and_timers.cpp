// src: verified against server.dll:0x7e03a0 (1 root, 3 .pdata rows, 133 B) via /GL + /LTCG.
// Canonical recipe: 14.29.30037 --profile valve -- /GL /fp:fast /Iwork/include.

#include "include/game_listen_host_and_timers.h"

// ScheduleDelayedCommand (server.dll:0x7e03a0, 3ch 133 B)
void CListenHostAndTimerOps::ScheduleDelayedCommand(void* pCtx, void* pTarget, const char* pszArg, float flDelay) {
    float flFireTime = 0.0f;
    if (flDelay > 0.0f) {
        flFireTime = (gpGlobals ? gpGlobals->GetCurTime() : 0.0f) + flDelay;
    }
    DispatchScheduledCommand(pCtx, pTarget, pszArg, flFireTime);
}
