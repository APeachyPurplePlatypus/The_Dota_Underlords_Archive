// src: RTTI (.?AVCInfoVisibilityBox@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_info_visibility_box.h);
//      str ("ENABLED", "DISABLED");
//      imp (tier0.dll!V_snprintf);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CInfoVisibilityBox engine methods (1 RVA / 165 B):
//   DrawDebugTextOverlays (0x3cd140, 165 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_visibility_box.h"

// server.dll:0x3cd140 (165 B)
int32_t CInfoVisibilityBox::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0) {
        char szBuf[64];
        V_snprintf(szBuf, sizeof(szBuf), m_bEnabled ? "ENABLED" : "DISABLED");
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
