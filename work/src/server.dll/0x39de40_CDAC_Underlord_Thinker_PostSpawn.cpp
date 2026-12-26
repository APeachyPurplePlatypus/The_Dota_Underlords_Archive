// src: RTTI (.?AVCDAC_Underlord_Thinker@@ in server.dll); FUN_0039de40;
//      schema (via include/w140_think_ents.h); global instance list at server.dll:0x1276b38
//      (unregistered again in the matched 0x39dfa0 body).
// Reconstructed CDAC_Underlord_Thinker PostSpawn override (337 B, chained): registers the thinker in the global
// list, runs the base post-spawn and schedules the first think at the current time.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/w140_think_ents.h"

// server.dll:0x39de40 (337 B)
void CDAC_Underlord_Thinker::FUN_0039de40(CEntityKeyValues* pKV) {
    UtlVector_AddToTail(g_vecUnderlordThinkers, this);
    CBaseEntity::Spawn(pKV);
    SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
}
