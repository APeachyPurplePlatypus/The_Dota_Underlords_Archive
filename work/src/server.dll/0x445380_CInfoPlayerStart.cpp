// src: RTTI (.?AVCInfoPlayerStart@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_info_player_start.h);
//      str ("Enabled: %s", "TRUE", "FALSE");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CInfoPlayerStart method (1 RVA / 190 B):
//   DrawDebugTextOverlays (0x445380, 190 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_info_player_start.h"

// server.dll:0x445380 (190 B)
int32_t CInfoPlayerStart::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nTextOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szTemp[512];
        V_snprintf(szTemp, sizeof(szTemp), "Enabled: %s", m_bDisabled ? "FALSE" : "TRUE");
        g_pTriggerEntityTextOverlay->AddEntityText(this, nTextOffset, szTemp, 0.0, 255, 255, 255, 255);
        ++nTextOffset;
    }
    return nTextOffset;
}
