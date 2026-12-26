// src: change callback registrations client.dll:0x2f8a78 ("animationLayerOpChanged") and 0x2f8aad ("animationLayerCycleReset");
//      schema CAnimationLayer (client.dll.json)
#include "../../include/source2/client_anim_overlay_controller_ops.h"

enum { ANIMATION_CHANGED = 0x10, SEQUENCE_CHANGED = 0x40 }; // guess: names
void NotifyInterpolationStarted(C_BaseEntity* pEntity, int nMode); // src: client.dll:0x262c50 guess: name

static inline CSkeletonInstance* SkeletonOf(CAnimationLayer* pLayer) {
    C_BaseAnimatingController* pController = reinterpret_cast<C_BaseAnimatingController*>(pLayer->m_pOverlayController);
    return pController ? pController->m_pSkeletonInstance : nullptr;
}

static inline C_BaseEntity* OwnerOf(C_BaseAnimatingOverlayController* pOverlayController) {
    CSkeletonInstance* const& pSkeleton = reinterpret_cast<C_BaseAnimatingController*>(pOverlayController)->m_pSkeletonInstance;
    return pSkeleton ? static_cast<C_BaseEntity*>(pSkeleton->m_pOwner) : nullptr;
}

// client.dll:0x5e0530 (114 B)
void AnimationLayer_OnOpChanged(CAnimationLayer* pLayer) {
    if (pLayer->m_pOverlayController)
        NotifyInterpolationStarted(OwnerOf(pLayer->m_pOverlayController), 0);
    bool bSequenceChanged = pLayer->m_op.m_bSequenceChangeNetworked;
    pLayer->m_op.m_bSequenceChangeNetworked = false;
    int nChangeFlags = !bSequenceChanged ? ANIMATION_CHANGED : (ANIMATION_CHANGED | SEQUENCE_CHANGED);
    SkeletonOf(pLayer)->InvalidateRecursive(nChangeFlags);
}
