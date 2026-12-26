// src: RTTI (.?AVCSkyCamera@@, .?AVC_SkyCamera@@);
//      disasm server.dll:0x94c360 (125 B, ??_G), 0x94c580 (246 B, 3 ch, Spawn);
//             client.dll:0x894680 (143 B, ??_G).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/sky_camera_g13.h"

CSkyCamera::~CSkyCamera() { // src: server.dll:0x94c360 (??_G, 125 B)
    CSkyCamera* pCur = g_pServerSkyCameras;
    CSkyCamera** ppPrev = &g_pServerSkyCameras;
    while (pCur) {
        if (pCur == this) {
            *ppPrev = pCur->m_pNext;
            break;
        }
        ppPrev = &pCur->m_pNext;
        pCur = *ppPrev;
    }
}

void CSkyCamera::SpawnSkyCamera() { // src: server.dll:0x94c580 (246 B, 3 ch)
    BaseSpawn();
    if (m_bUseAngles) {
        Vector& vDir = m_skyboxData.fog.dirPrimary.GetForModify();
        CGameSceneNode* pNode = m_pGameSceneNode;
        CalcWorldSpaceTransform(pNode);
        AngleVectorsSky(&pNode->m_angAbsRotation, &vDir, nullptr, nullptr);
        Vector& vNeg = m_skyboxData.fog.dirPrimary.GetForModify();
        vNeg.x = -vNeg.x;
        vNeg.y = -vNeg.y;
        vNeg.z = -vNeg.z;
    }
    uint32_t nArea = m_worldGroupId;
    if (nArea != m_skyboxData.m_nWorldGroupID) {
        m_skyboxData.NetworkStateChanged(
            offsetof(sky3dparams_t, m_nWorldGroupID), -1, ChangeAccessorFieldPathIndex_t(0xFFFFu));
        m_skyboxData.m_nWorldGroupID = nArea;
    }
}

C_SkyCamera::~C_SkyCamera() { // src: client.dll:0x894680 (??_G, 143 B)
    C_SkyCamera* pCur = g_pClientSkyCameras;
    C_SkyCamera** ppPrev = &g_pClientSkyCameras;
    while (pCur) {
        if (pCur == this) {
            *ppPrev = pCur->m_pNext;
            break;
        }
        ppPrev = &pCur->m_pNext;
        pCur = *ppPrev;
    }
}
