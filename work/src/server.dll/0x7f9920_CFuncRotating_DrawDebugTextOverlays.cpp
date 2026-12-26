// src: RTTI CFuncRotating; str "Speed cur (target): %3.2f (%3.2f)"; imp tier0.dll!V_snprintf
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w164_func_rotating.h"

// server.dll:0x7f9920 (281 B)
int32_t CFuncRotating::DrawDebugTextOverlays(uint64_t nFlags, uint32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "Speed cur (target): %3.2f (%3.2f)", GetMoveSpeed(m_flSpeed), GetMoveSpeed(m_flTargetSpeed));
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
