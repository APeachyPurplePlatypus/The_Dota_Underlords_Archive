// src: RTTI (.?AVNetworkVar_m_animationController@C_BodyComponentBaseAnimatingOverlay@@ in client.dll)
//      schema (work/schemas/client.dll.json: C_BaseAnimatingController 0x450, C_BaseAnimatingOverlayController 0x4b8)
//      disasm client.dll:0x5fd1d0, 0x5fbc60 (2 roots / 8 .pdata rows, 324 B)
//      reads client_base_animating_controller.h, client_entities.h, predictioncopy.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_anim_overlay_controller_ops.h"

// client.dll:0x5fd1d0 (178 B, 3 .pdata rows)
void C_BaseAnimatingOverlayControllerOps::EnumerateOverlaySubObjects(IAnimControllerVisitor* pVisitor) {
    pVisitor->Visit(m_iv_AnimOpHistory);
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(m_pSkeletonInstance);
    CAnimModelStrongHandle* pHandle = static_cast<CAnimModelStrongHandle*>(pSkel->m_modelState.m_hModel);
    if (pHandle && pHandle->m_pModel && AnimCtrlModel_GetPoseParamCount(pHandle->m_pModel) > 0) {
        pVisitor->Visit(m_iv_flPoseParameter);
    }
    pVisitor->Visit(m_SequenceTransitioner + 0x1d8);
    int32_t nCount = m_nOverlayInterpCount;
    for (int32_t i = 0; i < nCount; ++i) {
        pVisitor->Visit(&m_pOverlayInterps[i]);
    }
}

// client.dll:0x5fbc60 (146 B, 5 .pdata rows)
void C_BaseAnimatingOverlayControllerOps::UpdateOverlayInterpolation(
    CAnimUpdateContextArg a,
    CAnimUpdateContextArg b) {
    BaseUpdateInterpolation(a, b);
    if (g_pEntitySystem->m_bSymbolTableInitialized) {
        return;
    }
    int32_t nCount = m_nAnimOverlayCount;
    for (int32_t i = 0; i < nCount; ++i) {
        CAnimationLayer* pLayer = (i < m_nAnimOverlayCount) ? &m_pAnimOverlays[i] : nullptr;
        ResetClientAnimationLayer(pLayer);
    }
}
