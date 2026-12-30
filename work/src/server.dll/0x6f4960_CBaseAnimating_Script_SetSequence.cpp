// src: guess - server.dll:0x6f4960 resolves a sequence by name and sets it even when the lookup fails.
#include "source2/server_animation_sequences.h"

static void SetAnimationSequence(CBaseAnimating* pEntity, HSequence hSequence) {
    auto pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    ServerAnimation::ControllerForSkeleton(pSkeleton)->SetSequence(hSequence, static_cast<int>(ServerAnimation::SequenceMode::Set));
}

void CBaseAnimating::Script_SetSequence(const char* pszName) {
    auto pController = ServerAnimation::ControllerForSkeleton(m_pGameSceneNode->GetSkeletonInstance());
    HSequence hSequence = ServerAnimation::LookupModelSequence(pController, pszName);
    SetAnimationSequence(this, hSequence);
}
