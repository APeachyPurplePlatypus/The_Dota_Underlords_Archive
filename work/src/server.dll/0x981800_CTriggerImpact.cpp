// src: RTTI (.?AVCTriggerImpact@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_impact.h);
//      str ("Magnitude: %3.2f");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerImpact method (1 RVA / 181 B):
//   DrawDebugTextOverlays (0x981800, 181 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_impact.h"

// server.dll:0x981800 (181 B)
int32_t CTriggerImpact::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nOffset = Server_TriggerImpactBaseDrawOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szText[255];
        V_snprintf(szText, sizeof(szText), "Magnitude: %3.2f", m_flMagnitude);
        g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
