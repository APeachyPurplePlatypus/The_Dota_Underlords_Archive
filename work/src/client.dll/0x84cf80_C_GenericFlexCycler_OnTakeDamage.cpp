// src: RTTI .?AVC_GenericFlexCycler@@ (client.dll) slot 101; public Source SDK CCycler::OnTakeDamage (a hit shows the next sequence)
#include "../../include/source2/client_generic_flex_cycler.h"
#include "../../include/source2/studio_hdr.h"

static inline CSkeletonInstance* GetSkeleton(C_BaseAnimating* pEntity) {
    return static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
}
// guess: names. The animation controller for reading (scene node slot 8) and for writing (slot 9).
static inline ISkeletonAnimationController* ReadAnimationController(C_BaseAnimating* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}
static inline ISkeletonAnimationController* GetAnimationController(C_BaseAnimating* pEntity) {
    CSkeletonInstance* pSkeleton = GetSkeleton(pEntity);
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}
static inline bool IsValidSequence(C_BaseAnimating* pEntity, HSequence hSequence) {
    void* hModel = ReadAnimationController(pEntity)->m_pSkeletonInstance->m_modelState.m_hModel;
    const CStudioHdr* pModel = hModel ? *static_cast<const CStudioHdr**>(hModel) : nullptr;
    return pModel && pModel->IsValidSequence(hSequence);
}
static inline void SetSequence(C_BaseAnimating* pEntity, HSequence hSequence, int nFlags) {
    GetAnimationController(pEntity)->SetSequence(hSequence, nFlags);
}
static inline void SetCycle(ISkeletonAnimationController* pController, float flCycle) {
    if (pController->m_flBaseLayerCycle != flCycle) {
        pController->m_flBaseLayerCycle = flCycle;
        pController->m_pSkeletonInstance->InvalidateRecursive(0x10);
    }
}

// client.dll:0x84cf80 (305 B)
int C_GenericFlexCycler::OnTakeDamage(const CTakeDamageInfo& info) {
    if (m_nTestMode == 0 && GetModel()) {
        HSequence hCurrent = ReadAnimationController(this)->GetSequence();
        HSequence hSequence = static_cast<const CStudioHdr*>(GetModel())->GetNextSequence(hCurrent);
        if (!IsValidSequence(this, hSequence))
            hSequence.m_Value = 0;
        SetSequence(this, hSequence, 1);
        SetCycle(GetAnimationController(this), 0.0f);
    }
    return 0;
}
