// src: RTTI (.?AVCPointValueRemapper@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_value_remapper.h);
//      str ("    interp: %f");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h and server_entities.h read-only.
// Reconstructed Source 2 server CPointValueRemapper methods (2 RVAs / 311 B):
//   Spawn (0x90d030, 130 B), DrawDebugTextOverlays (0x90d340, 181 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_value_remapper.h"

// server.dll:0x90d030 (130 B)
void CPointValueRemapper::Spawn(CEntityKeyValues* pKV) {
    Server_ValueRemapperBaseSpawn(this, pKV);
    SetThink(&Server_ValueRemapperThink, 0.0f, nullptr, nullptr);
    float flCurTime = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
    SetNextThink(flCurTime, nullptr);
}

// server.dll:0x90d340 (181 B)
int32_t CPointValueRemapper::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szText[512];
        V_snprintf(szText, sizeof(szText), "    interp: %f", m_flPreviousValue);
        g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
