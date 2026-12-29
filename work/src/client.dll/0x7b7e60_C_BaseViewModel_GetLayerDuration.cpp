// src: RTTI (.?AVCSkeletonAnimationController@@, .?AVC_BaseAnimatingOverlayController@@);
//      called by C_BaseCombatWeapon (client.dll:0x7ac153, 0x7ada7c) on m_hViewModel[i]; twin of server.dll:0x7f19d0.
//      guess: function name (returns overlay layer 0 sequence duration for a viewmodel).
#include "source2/predictioncopy.h"
#include "source2/client_base_animating_sequence.h"

static inline C_BaseAnimatingOverlayController* GetOverlayController(C_BaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    CSkeletonAnimationController* pController = pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
    return dynamic_cast<C_BaseAnimatingOverlayController*>(pController);
}

static inline C_BaseAnimatingOverlayController* GetOverlayControllerForAnim(C_BaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    CSkeletonAnimationController* pController = pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
    return dynamic_cast<C_BaseAnimatingOverlayController*>(pController);
}

static inline CSkeletonAnimationController* GetAnimController(C_BaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
}

static inline CAnimationLayer* GetAnimOverlay(C_BaseAnimatingOverlayController* pCtrl, int iIndex) {
    return iIndex >= 0 && iIndex < pCtrl->m_AnimOverlay.Count() ? &pCtrl->m_AnimOverlay.Element(iIndex) : nullptr;
}

// client.dll:0x7b7e60 (234 B, 3-chunk chain)
float GetViewModelLayerDuration(C_BaseViewModel* pViewModel) {
    if (GetOverlayController(pViewModel)->m_AnimOverlay.Count() > 0) {
        CAnimationLayer* pLayer = GetAnimOverlay(GetOverlayControllerForAnim(pViewModel), 0);
        HSequence hSeq(pLayer->m_op.m_hSequence);
        return GetAnimController(pViewModel)->SequenceDuration(hSeq);
    }
    return 0.0f;
}
