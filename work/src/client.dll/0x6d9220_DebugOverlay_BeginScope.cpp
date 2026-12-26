// src: RTTI .?AVCDebugOverlayGameSystem@@ (vtable client.dll:0xe531d0, visualizer slots 0xe531a8);
//      callers client.dll:0x2ad0d2 (CUtlStringToken 0x1ca229f8) and 0x2ad300 (CUtlStringToken 0x3b04fa7c);
//      CUtlHashtable walk (tier1/utlhashtable.h) + CUtlStringToken (tier1_containers.h).
// Recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.
#include "source2/debug_overlay_game_system.h"

#define FOR_EACH_HASHTABLE(table, iter) \
    for (unsigned int iter = (table).FirstHandle(); iter != (table).InvalidHandle(); iter = (table).NextHandle(iter)) // public SDK utlhashtable.h

// src: guess - DebugOverlay_BeginScope pushes and clears a named debug-overlay scope token globally and on every spawn group overlay.
// client.dll:0x6d9220 (292 B, chained: 0x6d9220 + 0x6d929d + 0x6d9334)
void DebugOverlay_BeginScope(CUtlStringToken scope) {
    CDebugOverlayGameSystem* pSystem = g_pDebugOverlayGameSystem;
    g_pCurrentDebugOverlay->PushScope(static_cast<int32_t>(scope.m_nHashCode));
    g_pCurrentDebugOverlay->ClearScope(static_cast<int32_t>(scope.m_nHashCode));
    FOR_EACH_HASHTABLE(pSystem->m_SpawnGroupOverlays, i) {
        SpawnGroupDebugOverlays_t& overlays = pSystem->m_SpawnGroupOverlays.Element(i);
        overlays.m_nScope = static_cast<int32_t>(scope.m_nHashCode);
        IDebugOverlay* pOverlay = pSystem->GetActiveOverlay(overlays);
        if (pOverlay) {
            pOverlay->PushScope(static_cast<int32_t>(scope.m_nHashCode));
            pOverlay->ClearScope(static_cast<int32_t>(scope.m_nHashCode));
        }
    }
}
