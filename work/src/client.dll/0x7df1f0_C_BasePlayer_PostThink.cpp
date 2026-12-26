// src: RTTI .?AVC_BasePlayer@@ (client.dll vtable 0xe60fb0) slot 353; public Source SDK game/client/c_baseplayer.cpp C_BasePlayer::PostThink
#include "../../include/source2/client_entities.h"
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

enum { LIFE_RESPAWNABLE = 3 }; // src: public SDK const.h

// client.dll:0x7df1f0 (334 B)
void C_BasePlayer::PostThink() {
    if (IsAlive() || m_lifeState == LIFE_RESPAWNABLE) {
        UpdateCollisionBounds();
        ItemPostFrame();
        if ((m_fFlags & 1) && m_Local.m_flFallVelocity != 0.0f)
            m_Local.m_flFallVelocity = 0.0f;
    }
    // Don't allow a bogus sequence on the player
    HSequence hSequence = ReadAnimationController(this)->GetSequence();
    if (!IsValidSequence(this, hSequence)) {
        HSequence hFirst = { 0 };
        GetAnimationController(this)->SetSequence(hFirst, 0);
    }
    StudioFrameAdvance(0);
    if (GetModel())
        GetAnimationController(this)->DispatchAnimEvents(m_flAnimTime, this);
}
