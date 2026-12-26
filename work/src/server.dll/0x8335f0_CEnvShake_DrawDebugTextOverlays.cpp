// src: RTTI (.?AVCEnvShake@@ in server.dll)
// src: str "    magnitude: %f", "    frequency: %f", "    duration: %f", "    radius: %f"
// server.dll:0x8335f0 (chained, 518 B)
// The frozen CEnvShake header declares only UpdateOnRemove/Spawn; the overlay method is
// defined here through a local class redeclaration that mirrors the schema layout.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_info_visibility_box.h"

class CEnvShake : public CPointEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x8335f0

    CUtlSymbolLarge m_limitToEntity; // +0x440 src: schema
    float m_Amplitude;               // +0x448 src: schema
    float m_Frequency;               // +0x44c src: schema
    float m_Duration;                // +0x450 src: schema
    float m_Radius;                  // +0x454 src: schema
    float m_stopTime;                // +0x458 src: schema
    float m_nextShake;               // +0x45c src: schema
    float m_currentAmp;              // +0x460 src: schema
    Vector m_maxForce;               // +0x464 src: schema
    void* m_pShakeController;        // +0x470
    uint64_t m_shakeCallback[3];     // +0x478
};
static_assert(offsetof(CEnvShake, m_Amplitude) == 0x448, "CEnvShake::m_Amplitude");
static_assert(offsetof(CEnvShake, m_Radius) == 0x454, "CEnvShake::m_Radius");
static_assert(sizeof(CEnvShake) == 0x490, "CEnvShake size");

int32_t CEnvShake::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "    magnitude: %f", m_Amplitude);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "    frequency: %f", m_Frequency);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "    duration: %f", m_Duration);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "    radius: %f", m_Radius);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
