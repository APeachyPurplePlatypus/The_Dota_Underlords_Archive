// src: RTTI (.?AVCFogController@@ in server.dll)
// src: schema (work/schemas/server.dll.json CFogController sizeof 0x4a8, fogparams_t sizeof 0x60)
// src: str "State: %s", "Off", "Start: %3.0f", "End  : %3.0f", "1) Red  : %i", "1) Green: %i", "1) Blue : %i",
//      "2) Red  : %i", "2) Green: %i", "2) Blue : %i", "HDR Color Scale: %0.3f"
// server.dll:0x3ca8c0 (chained, 1091 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_visibility_box.h"

struct color32 {
    uint8_t r, g, b, a;
};

class CFogController : public CBaseEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x3ca8c0

    fogparams_t m_fog;           // +0x440 src: schema
    bool m_bUseAngles;           // +0x4a0 src: schema
    int32_t m_iChangedVariables; // +0x4a4 src: schema
};
static_assert(offsetof(CFogController, m_fog) == 0x440, "CFogController::m_fog");
static_assert(sizeof(CFogController) == 0x4a8, "CFogController size");

// The shared fogparams_t declares the float fields as uint32_t storage.
static inline const float& AsFloat(const uint32_t& v) {
    return reinterpret_cast<const float&>(v);
}

static inline const color32& AsColor32(const uint32_t& c) {
    return reinterpret_cast<const color32&>(c);
}

int32_t CFogController::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "State: %s", m_fog.enable ? "On" : "Off");
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "Start: %3.0f", AsFloat(m_fog.start));
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "End  : %3.0f", AsFloat(m_fog.end));
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "1) Red  : %i", AsColor32(m_fog.colorPrimary).r);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "1) Green: %i", AsColor32(m_fog.colorPrimary).g);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "1) Blue : %i", AsColor32(m_fog.colorPrimary).b);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "2) Red  : %i", AsColor32(m_fog.colorSecondary).r);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "2) Green: %i", AsColor32(m_fog.colorSecondary).g);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "2) Blue : %i", AsColor32(m_fog.colorSecondary).b);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "HDR Color Scale: %0.3f", AsFloat(m_fog.HDRColorScale));
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
