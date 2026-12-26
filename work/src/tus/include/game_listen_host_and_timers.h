#pragma once
// src: RTTI/disasm (server.dll:0x7e03a0);
//      verified against server.dll (1 root, 3 .pdata rows, 133 B) via /GL + /LTCG.
// Standalone Source 2 server delayed-command scheduling header
// (lives under work/src/tus/include/; reads frozen server_entities.h 100% read-only;
//  zero new struct layouts, zero spacers, zero frozen-header edits, zero shadow structs,
//  zero pad virtuals).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

extern void DispatchScheduledCommand(void* pCtx, void* pTarget, const char* pszArg, float flFireTime); // src: server.dll:0x7ddde0

struct CListenHostAndTimerOps {
    static void ScheduleDelayedCommand(void* pCtx, void* pTarget, const char* pszArg, float flDelay); // server.dll:0x7e03a0 (3ch, 133 B)
};
