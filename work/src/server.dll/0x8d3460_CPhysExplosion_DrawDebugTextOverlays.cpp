// src: RTTI (.?AVCPhysExplosion@@ in server.dll)
// src: str "    magnitude: %f", "    limit to: %s"
// server.dll:0x8d3460 (chained, 319 B)
// Local class redeclaration mirroring the schema layout (leading members only).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_info_visibility_box.h"

class CPhysExplosion : public CPointEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x8d3460

    bool m_bExplodeOnSpawn;            // +0x440 src: schema
    float m_damage;                    // +0x444 src: schema
    float m_radius;                    // +0x448 src: schema
    CUtlSymbolLarge m_targetEntityName; // +0x450 src: schema
    float m_flInnerRadius;             // +0x458 src: schema
    float m_flPushScale;               // +0x45c src: schema
};
static_assert(offsetof(CPhysExplosion, m_damage) == 0x444, "CPhysExplosion::m_damage");
static_assert(offsetof(CPhysExplosion, m_targetEntityName) == 0x450, "CPhysExplosion::m_targetEntityName");

int32_t CPhysExplosion::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x800) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "    magnitude: %f", m_damage);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        const char* pszName = m_targetEntityName.m_pString ? m_targetEntityName.m_pString : "";
        V_snprintf(szBuf, sizeof(szBuf), "    limit to: %s", pszName);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
