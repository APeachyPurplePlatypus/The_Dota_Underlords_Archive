// src: guess - server.dll:0x6f4a10 (166 B), looks up the sequence before acquiring the writable controller.
#include "source2/server_animation_sequences.h"

static void ResetSequence(CGameSceneNode* pSceneNode, HSequence hSequence) {
    auto pSkeleton = static_cast<CSkeletonInstance*>(pSceneNode->GetSkeletonForAnim());
    ServerAnimation::ControllerForSkeleton(pSkeleton)->SetSequence(hSequence, static_cast<int>(ServerAnimation::SequenceMode::Reset));
}

void CBaseAnimating::Script_ResetSequence(const char* pszName) {
    auto pController = ServerAnimation::ControllerForSkeleton(m_pGameSceneNode->GetSkeletonInstance());
    HSequence hSequence = ServerAnimation::LookupModelSequence(pController, pszName);
    ResetSequence(m_pGameSceneNode, hSequence);
}
