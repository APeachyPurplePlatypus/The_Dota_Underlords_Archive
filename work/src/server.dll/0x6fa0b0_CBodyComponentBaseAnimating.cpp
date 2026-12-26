// src: RTTI (.?AVCBodyComponentBaseAnimating@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBodyComponentBaseAnimating 0x870 [2 fields]);
//      reads client_body_component_base_animating.h & server_animating_controller.h read-only.
// Reconstructed Source 2 server CBodyComponentBaseAnimating::SetSequenceByName (server.dll:0x6fa0b0, 83 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_body_component_base_animating.h"

// server.dll:0x6fa0b0 (83 B)
void CBodyComponentBaseAnimating::SetSequenceByName(const char* pszName) {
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
