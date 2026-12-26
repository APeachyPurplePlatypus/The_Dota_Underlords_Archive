// src: RTTI (.?AVCRagdollManager@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_ragdoll_manager.h);
//      str ("max ragdoll count: %d");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h and server_entities.h read-only.
// Reconstructed Source 2 server CRagdollManager method (1 RVA / 173 B):
//   DrawDebugTextOverlays (0x92dcd0, 173 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_ragdoll_manager.h"

// server.dll:0x92dcd0 (173 B)
int32_t CRagdollManager::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szText[512];
        V_snprintf(szText, sizeof(szText), "max ragdoll count: %d", static_cast<int32_t>(m_iCurrentMaxRagdollCount));
        g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
