// src: RTTI (.?AVCEnvBeam@@ in server.dll)
// src: str "start: (%.2f,%.2f,%.2f)", "end  : (%.2f,%.2f,%.2f)"
// server.dll:0x7f5a60 (chained, 441 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/CEnvBeam.h"
#include "../../include/source2/server_info_visibility_box.h"

int32_t CEnvBeam::DrawDebugTextOverlays(uint64_t nFlags, uint32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "start: (%.2f,%.2f,%.2f)", m_pGameSceneNode->GetAbsOrigin().x, m_pGameSceneNode->GetAbsOrigin().y, m_pGameSceneNode->GetAbsOrigin().z);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        V_snprintf(szBuf, sizeof(szBuf), "end  : (%.2f,%.2f,%.2f)", m_vecEndPos.x, m_vecEndPos.y, m_vecEndPos.z);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
