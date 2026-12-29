// src: RTTI (.?AVC_BaseAnimating@@ in client.dll, vtable 0xe20598 slot 217);
//      public Source SDK game/shared/baseanimating.cpp SetPoseParameter pattern
#include "source2/client_entities.h"
#include "source2/client_entity_model.h"
#include "source2/studio_hdr.h"

float Studio_SetPoseParameter(const CStudioHdr* pStudioHdr, int iParameter, float flValue, float& ctlValue); // src: client.dll:0xaeb960

static inline ISkeletonAnimationController* GetAnimationController(const C_BaseAnimating* pAnimating) { // src: guess - fetches controller via game scene node skeleton
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline CStudioHdr* StudioHdrOf(const CSkeletonInstance* pSkeleton) { // src: guess - dereferences model strong handle
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pSkeleton->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

static inline float SetPoseParameter(ISkeletonAnimationController* pController, int iParameter, float flValue) {
    CStudioHdr* pStudioHdr = StudioHdrOf(pController->m_pSkeletonInstance);
    if (!pStudioHdr)
        return flValue;
    float flNewValue;
    flValue = Studio_SetPoseParameter(pStudioHdr, iParameter, flValue, flNewValue);
    if (iParameter >= 0 && iParameter < pStudioHdr->GetNumPoseParameters() && flNewValue != pController->m_flPoseParameter.Get(iParameter)) {
        pController->m_flPoseParameter.Set(iParameter, flNewValue);
        if (!pController->m_pAnimGraphInstance)
            pController->m_pSkeletonInstance->InvalidateRecursive(0x10);
    }
    return flValue;
}

// client.dll:0x5e8280 (368 B, 7 chained chunks)
void C_BaseAnimating::ResetPoseParameters() {
    CSkeletonInstance* pSkeleton = GetEntitySkeleton(this);
    CStudioHdr* pStudioHdr = pSkeleton ? StudioHdrOf(pSkeleton) : nullptr;
    if (!pStudioHdr)
        return;
    for (int i = 0; i < pStudioHdr->GetNumPoseParameters(); i++)
        ::SetPoseParameter(GetAnimationController(this), i, 0.0f);
}
