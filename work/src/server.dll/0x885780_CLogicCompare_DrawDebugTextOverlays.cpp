// src: RTTI (.?AVCLogicCompare@@ in server.dll)
// src: str "    Initial Value: %f", "    Compare Value: %f"
// server.dll:0x885780 (chain, 3+ chunks, 272 B total in inventory terms)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/CLogicCompare.h"

int32_t CLogicCompare::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "    Initial Value: %f", m_flInValue);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "    Compare Value: %f", m_flCompareValue);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
