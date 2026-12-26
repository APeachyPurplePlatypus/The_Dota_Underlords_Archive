// src: str ("__DefaultScriptThinkContext" @ server.dll:0xe12a38); FUN_003a5850 (SetThink core), MurmurHash2 seed 0x31415926.
// Reconstructed CBaseEntity script think-context scheduler (server.dll:0x3a6140, 294 B).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w139_think_context.h"

void FUN_00095180(); // src: server.dll:0x95180 (script think trampoline)

// server.dll:0x3a6140 (294 B); method on CBaseEntity, name unknown.
void FUN_003a6140(CBaseEntity* pEnt, const char* pszContext, void* pScriptFn, float flDelay) {
    if (!pszContext || !*pszContext) {
        pszContext = "__DefaultScriptThinkContext";
    }
    if (pScriptFn) {
        CThinkContextHash hContext(pszContext);
        FUN_003a5850(pEnt, &FUN_00095180, (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + flDelay, hContext, pScriptFn);
    } else {
        CThinkContextHash hContext(pszContext);
        FUN_003a5850(pEnt, nullptr, 0.0f, hContext, nullptr);
    }
}
