// src: RTTI (.?AVC_BodyComponentBaseAnimating@@ in client.dll:0x5f2de0)
// Reconstructed C_BodyComponentBaseAnimating::SetSequenceByName.

#include "../../include/source2/client_body_component_base_animating.h"

void C_BodyComponentBaseAnimating::SetSequenceByName(const char* pszName) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetAnimationController()->m_pSkeletonInstance);
    CAnimModelStrongHandle* pRef = static_cast<CAnimModelStrongHandle*>(pSkeleton->m_modelState.m_hModel);
    if (pRef) {
        int32_t nSeq;
        AnimModel_LookupSequence(pRef->m_pModel, &nSeq, pszName);
        if (nSeq != -1) {
            SetSequence(nSeq);
        }
    }
}
