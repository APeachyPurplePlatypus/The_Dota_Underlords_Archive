// src: RTTI (.?AVCLogicBranch@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_branch.h);
//      str ("Branch value: %s", "TRUE", "FALSE");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CLogicBranch method (1 RVA / 190 B):
//   DrawDebugTextOverlays (0x886460, 190 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_logic_branch.h"

// server.dll:0x886460 (190 B)
int32_t CLogicBranch::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szText[512];
        V_snprintf(szText, sizeof(szText), "Branch value: %s", m_bInValue ? "TRUE" : "FALSE");
        g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
