// src: RTTI (.?AVCWorldTextSceneObjectDesc@@ in client.dll:0x87bc30, 0x87c700)
// Reconstructed Source 2 CWorldTextSceneObjectDesc methods (DrawArray, ComputeBounds).

#include "../../include/source2/client_worldtext_sceneobject.h"

// client.dll:0x87bc30 (164 B)
void CWorldTextSceneObjectDesc::DrawArray(void* pRenderContext, void* pList, int32_t nCount,
                                          void* pView, void* pLayer, void* pExtra) {
    DrawPass(true, pRenderContext, pList, nCount, pView, pLayer, pExtra);
    DrawPass(false, pRenderContext, pList, nCount, pView, pLayer, pExtra);
}

// client.dll:0x87c700 (145 B)
void CWorldTextSceneObjectDesc::ComputeBounds(CWorldTextSceneObject* pObj) {
    WorldTextVec3_t vLocalMin;
    vLocalMin.x = pObj->m_flBoundsMinX;
    vLocalMin.y = pObj->m_flBoundsMinY;
    vLocalMin.z = 0.0f;

    WorldTextVec3_t vLocalMax;
    vLocalMax.x = pObj->m_flBoundsMinX + pObj->m_flBoundsWidth;
    vLocalMax.y = pObj->m_flBoundsMinY + pObj->m_flBoundsHeight;
    vLocalMax.z = 0.0f;

    WorldTextVec3_t vWorldMin;
    WorldTextVec3_t vWorldMax;
    WorldTextTransformAABB(SceneObjectTransform(pObj), vLocalMin, vLocalMax, vWorldMin, vWorldMax);
    g_pSceneSystem->SetObjectBounds(pObj, vWorldMin, vWorldMax);
}
