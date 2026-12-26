// src: RTTI (.?AVC_BaseAnimatingController@@ in client.dll:0x5f9670)
// Reconstructed C_BaseAnimatingController::CollectSubObjects.

#include "../../include/source2/client_base_animating_controller.h"

void C_BaseAnimatingController::CollectSubObjects(IAnimControllerVisitor* pVisitor) {
    pVisitor->Visit(&m_iv_AnimOpHistory);
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pSkeletonInstance);
    CAnimModelStrongHandle* pRef = static_cast<CAnimModelStrongHandle*>(pSkeleton->m_modelState.m_hModel);
    if (pRef && pRef->m_pModel && AnimCtrlModel_GetPoseParamCount(pRef->m_pModel) > 0) {
        pVisitor->Visit(&m_iv_flPoseParameter);
    }
    pVisitor->Visit(&m_SequenceTransitioner[0x1d8]);
}
