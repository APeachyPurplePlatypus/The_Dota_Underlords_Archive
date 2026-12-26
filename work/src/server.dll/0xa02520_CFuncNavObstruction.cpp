// src: RTTI (.?AVCFuncNavObstruction@@ in server.dll, COL off=0x0 & MI @ +0x638);
//      schema (work/schemas/server.dll.json via work/include/source2/server_func_nav_obstruction.h);
//      str ("Obstructing nav", "Not obstructing nav");
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CFuncNavObstruction methods (2 RVAs / 402 B):
//   GetObstacleBounds (0xa02520, 236 B), DrawDebugTextOverlays (0xa02610, 166 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_func_nav_obstruction.h"

// server.dll:0xa02520 (236 B)
void CFuncNavObstruction::GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng) {
    CBaseEntity* pOuter = static_cast<CBaseEntity*>(m_Collision.m_pOuter);
    CGameSceneNode* pNode = pOuter->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    pOrigin->x = pNode->m_vecAbsOrigin.x;
    pOrigin->y = pNode->m_vecAbsOrigin.y;
    pOrigin->z = pNode->m_vecAbsOrigin.z;
    pMins->x = m_Collision.m_vecMins.x;
    pMins->y = m_Collision.m_vecMins.y;
    pMins->z = m_Collision.m_vecMins.z;
    pMaxs->x = m_Collision.m_vecMaxs.x;
    pMaxs->y = m_Collision.m_vecMaxs.y;
    pMaxs->z = m_Collision.m_vecMaxs.z;
    const QAngle* pSrcAng;
    if ((m_Collision.m_nSolidType & 0xfd) != 0) {
        CBaseEntity* pOuter2 = static_cast<CBaseEntity*>(m_Collision.m_pOuter);
        CGameSceneNode* pNode2 = pOuter2->m_pGameSceneNode;
        pNode2->UpdateWorldSpace();
        pSrcAng = &pNode2->m_angAbsRotation;
    } else {
        pSrcAng = &vec3_angle;
    }
    pAng->x = pSrcAng->x;
    pAng->y = pSrcAng->y;
    pAng->z = pSrcAng->z;
}

// server.dll:0xa02610 (166 B)
int32_t CFuncNavObstruction::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_NavObstructionBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        if (IsNavObstructionEnabled()) {
            Server_NavObstructionEntityText(g_pNavObstructionDebugOverlay, this, nOffset, "Obstructing nav", static_cast<double>(0.01023f), 255, 255, 255, 255);
        } else {
            Server_NavObstructionEntityText(g_pNavObstructionDebugOverlay, this, nOffset, "Not obstructing nav", static_cast<double>(0.01023f), 255, 255, 255, 255);
        }
        ++nOffset;
    }
    return nOffset;
}
