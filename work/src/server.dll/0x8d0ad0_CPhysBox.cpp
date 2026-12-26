// src: RTTI (.?AVCPhysBox@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_box.h);
//      str ("Nav ignore = %s", "true", "false");
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPhysBox methods (1 RVA / 246 B):
//   DrawDebugTextOverlays (0x8d0ad0, 246 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_box.h"

namespace {
inline float PhysBox_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}
} // namespace

// server.dll:0x8d0ad0 (246 B)
int32_t CPhysBox::DrawDebugTextOverlays(uint64_t nBits, int32_t nFlags) {
    int32_t nOffset = Server_PhysBoxBaseDrawDebugTextOverlays(this, nBits, nFlags);
    if ((nBits & 1) && (nFlags & 0x800)) {
        CPhysBoxFmtBuf fmtBuf;
        bool bIgnored = !(PhysBox_GetCurTime() > m_flNavIgnoreUntilTime);
        const char* pszRaw = Server_PhysBoxFormatText(&fmtBuf, "Nav ignore = %s", bIgnored ? "true" : "false");
        Server_PhysBoxAddEntityTextOverlay(g_pPhysBoxDebugOverlay, this, nOffset, pszRaw + 9, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
