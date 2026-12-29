// src: RTTI (.?AVCNavVolumeMarkupVolume@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_navvolume.h).
// Reconstructed Source 2 server CNavVolumeMarkupVolume::UpdateBounds (server.dll:0xa55b50, 395 B).
// Compiler: MSVC 14.29.30148, profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_navvolume.h"

static inline const matrix3x4_t& EntityToWorldTransform(CBaseModelEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// server.dll:0xa55b50 (395 B)
void CNavVolumeMarkupVolume::UpdateBounds() {
    if (m_pMarkupEntity) {
        m_vLocalMins = m_pMarkupEntity->m_Collision.OBBMins();
        m_vLocalMaxs = m_pMarkupEntity->m_Collision.OBBMaxs();
        m_matTransform = EntityToWorldTransform(m_pMarkupEntity);
        TransformAABB(m_matTransform, m_vLocalMins, m_vLocalMaxs, m_vWorldMins, m_vWorldMaxs);
    } else {
        m_vLocalMins = g_NavVec3Origin;
        m_vLocalMaxs = g_NavVec3Origin;
        m_vWorldMins = g_NavVec3Origin;
        m_vWorldMaxs = g_NavVec3Origin;
        SetIdentityMatrix(m_matTransform);
    }
}
