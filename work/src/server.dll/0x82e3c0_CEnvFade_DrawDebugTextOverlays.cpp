// src: RTTI (.?AVCEnvFade@@ in server.dll)
// src: str "    duration: %f", "    hold time: %f"
// server.dll:0x82e3c0 (chained, 314 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_info_visibility_box.h"

class CEnvFade : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x82e3c0

    uint32_t m_fadeColor;   // +0x440 src: schema
    float m_Duration;       // +0x444 src: schema
    float m_HoldDuration;   // +0x448 src: schema
};
static_assert(offsetof(CEnvFade, m_Duration) == 0x444, "CEnvFade::m_Duration");
static_assert(offsetof(CEnvFade, m_HoldDuration) == 0x448, "CEnvFade::m_HoldDuration");

int32_t CEnvFade::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "    duration: %f", m_Duration);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "    hold time: %f", m_HoldDuration);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
