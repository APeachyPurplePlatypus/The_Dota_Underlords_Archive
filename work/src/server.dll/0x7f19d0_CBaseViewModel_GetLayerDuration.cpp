// src: RTTI (.?AVCSkeletonAnimationController@@, .?AVCBaseAnimatingOverlayController@@);
//      called by CBaseCombatWeapon (server.dll:0x7cbd00, 0x7cd6b0) on m_hViewModel[i]; twin of client.dll:0x7b7e60.
//      guess: function name (returns overlay layer 0 sequence duration for a viewmodel).
#include "source2/server_animating_controller.h"
#include "source2/server_viewmodel.h"

static inline CBaseAnimatingOverlayController* GetOverlayController(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    CSkeletonAnimationController* pController = pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
    return dynamic_cast<CBaseAnimatingOverlayController*>(pController);
}

static inline CBaseAnimatingOverlayController* GetOverlayControllerForAnim(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    CSkeletonAnimationController* pController = pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
    return dynamic_cast<CBaseAnimatingOverlayController*>(pController);
}

static inline CSkeletonAnimationController* GetAnimController(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// server.dll:0x7f19d0 (234 B, 3-chunk chain)
float GetViewModelLayerDuration(CBaseViewModel* pViewModel) {
    if (GetOverlayController(pViewModel)->m_AnimOverlay.Count() > 0) {
        CAnimationLayer* pLayer = GetOverlayControllerForAnim(pViewModel)->GetAnimOverlay(0);
        HSequence hSeq = { pLayer->m_op.m_hSequence };
        return GetAnimController(pViewModel)->SequenceDuration(hSeq);
    }
    return 0.0f;
}
