// src: RTTI (.?AVCPanoramaWorldPanelSceneObjectDesc@@,
//            .?AV?$ISceneObjectDescBase@VCPanoramaWorldPanelSceneObject@@@@,
//            .?AVISceneObjectDesc@@, .?AVCSceneObject@@, .?AVCBasePanelSceneObject@@,
//            .?AVCPanoramaWorldPanelSceneObject@@ in client.dll)
//      str "panorama_world_panel" @ 0xd01058
// Reconstructed Source 2 CPanoramaWorldPanelSceneObjectDesc methods (client.dll, 2 RVAs / +476 B):
//   DrawDebugOverlay (0x0789f0, 282 B),
//   ComputeBounds (0x079ca0, 194 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_worldpanel_scenedesc.h"

// client.dll:0x0789f0 (282 B)
void CPanoramaWorldPanelSceneObjectDesc::DrawDebugOverlay(
    void* pUnused1, CWpDrawEntry* pEntry, IWpRenderContext* pRenderCtx) {
    (void)pUnused1;
    IWpDebugOverlay* pOverlay = pRenderCtx->GetDebugOverlay();
    CPanoramaWorldPanelSceneObject* pObj = pEntry->m_pObj;
    CWpVec3 vMins;
    CWpVec3 vMaxs;
    g_pSceneSystem->GetObjectBounds(pObj, vMins, vMaxs);

    pOverlay->AddBoxOverlay(g_WpVecZero, vMins, vMaxs, g_WpAnglesZero, CWpColor{ 255, 255, 255, 255 }, false, 0.0);

    WpDebugOverlayAddText(
        pOverlay, SceneObjectTransform(pObj).GetOrigin(), 0, 0.0f, 255, 255, 255, 255, 0.0, "panorama_world_panel");
}

// client.dll:0x079ca0 (194 B)
void CPanoramaWorldPanelSceneObjectDesc::ComputeBounds(CPanoramaWorldPanelSceneObject* pObj) {
    CWpMatrix3x4 mat = SceneObjectTransform(pObj);
    float flDepth = pObj->m_flDepthOffset;
    CWpVec3 vOrigin = { mat.m[0][3], mat.m[1][3], mat.m[2][3] };
    CWpVec3 vForward = { mat.m[0][2], mat.m[1][2], mat.m[2][2] };
    vOrigin.x += vForward.x * flDepth;
    vOrigin.y += vForward.y * flDepth;
    vOrigin.z += vForward.z * flDepth;
    mat.m[0][3] = vOrigin.x;
    mat.m[1][3] = vOrigin.y;
    mat.m[2][3] = vOrigin.z;

    CWpVec3 vWorldMins;
    CWpVec3 vWorldMaxs;
    WpTransformAABB(mat, pObj->m_vLocalMins, pObj->m_vLocalMaxs, vWorldMins, vWorldMaxs);
    g_pSceneSystem->SetObjectBounds(pObj, vWorldMins, vWorldMaxs);
}
