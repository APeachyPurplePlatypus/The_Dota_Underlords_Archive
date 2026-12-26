// src: RTTI (.?AVCTriggerLook@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_look.h);
//      str ("Time:   %3.2f");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h & server_entities.h read-only.
// Reconstructed Source 2 server CTriggerLook debug overlay method (1 RVA / 204 B):
//   DrawDebugTextOverlays (0x9760e0, 204 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_look.h"

// server.dll:0x9760e0 (204 B)
int32_t CTriggerLook::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nOffset = CBaseTrigger::DrawDebugTextOverlays(nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szText[255];
        float flLooked = (m_flLookTimeTotal > 0.0f) ? m_flLookTimeTotal : 0.0f;
        V_snprintf(szText, sizeof(szText), "Time:   %3.2f", static_cast<double>(m_flLookTime - flLooked));
        g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
