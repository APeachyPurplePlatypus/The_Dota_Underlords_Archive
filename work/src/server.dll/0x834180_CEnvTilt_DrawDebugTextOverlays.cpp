// src: RTTI (.?AVCEnvTilt@@ in server.dll)
// src: str "    duration: %f", "    radius: %f"
// server.dll:0x834180
// The frozen CEnvTilt header declares only Spawn; the overlay method is defined here as a
// member through a local class redeclaration that mirrors the schema layout.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_visibility_box.h"

class CEnvTilt : public CPointEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x834180

    float m_Duration;  // +0x440
    float m_Radius;    // +0x444
    float m_TiltTime;  // +0x448
    float m_stopTime;  // +0x44c
};
static_assert(offsetof(CEnvTilt, m_Duration) == 0x440, "CEnvTilt::m_Duration");
static_assert(sizeof(CEnvTilt) == 0x450, "CEnvTilt size");

int32_t CEnvTilt::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "    duration: %f", m_Duration);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "    radius: %f", m_Radius);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
