// src: str "g_TimeOfDayEntity", "g_TimeOfDayKeyValues", "g_GameTime", "g_IsToolObject"; the callers (server.dll:0x3b7410,
//      0x3bd380, 0x3bd6d0, 0x3be3d0 parts) run the script afterwards
#include "../../include/source2/vscript_concmd_g13.h"

// guess: name. Sets the globals that a time of day script reads.
// server.dll:0x3b8950
void SetTimeOfDayScriptValues(void* hScope, void* hEntity, void* hKeyValues, float flGameTime, bool bIsToolObject, IVScriptVM* pScriptVM) {
    pScriptVM->SetValue(hScope, "g_TimeOfDayEntity", VScriptVariant_t(hEntity));
    pScriptVM->SetValue(hScope, "g_TimeOfDayKeyValues", VScriptVariant_t(hKeyValues));
    pScriptVM->SetValue(hScope, "g_GameTime", VScriptVariant_t(flGameTime));
    pScriptVM->SetValue(hScope, "g_IsToolObject", VScriptVariant_t(bIsToolObject));
}
