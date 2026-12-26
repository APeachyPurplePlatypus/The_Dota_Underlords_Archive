// src: RTTI (.?AVCPointCamera@@);
//      disasm server.dll:0x3d1b50 (110 B).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/point_camera_g13.h"

static inline uint32_t GetEntitySpawnGroupHandle(const CEntityInstance* pEnt) {
    return pEnt->m_pEntity ? pEnt->m_pEntity->m_nFlagsHigh : 0u;
}

void CPointCamera::UpdateOnRemoveCamera() { // src: server.dll:0x3d1b50 (110 B)
    BaseCameraUpdateOnRemove();
    if (IsPointCameraMainSpawnGroup(GetEntitySpawnGroupHandle(this))) {
        CPointCamera* pCur = g_pServerPointCameras;
        CPointCamera** ppPrev = &g_pServerPointCameras;
        while (pCur) {
            if (pCur == this) {
                *ppPrev = pCur->m_pNext;
                return;
            }
            ppPrev = &pCur->m_pNext;
            pCur = *ppPrev;
        }
    }
}
