// src: guess - CBaseAnimating current sequence name, server.dll:0x6f4880
// src: str "Not Found!", "No model!"
#include "source2/server_animation_sequences.h"

const char* GetSequenceName(CStudioHdr* pStudioHdr, HSequence hSequence); // src: guess - server.dll:0xba1370

static CSkeletonAnimationController* GetAnimationController(const CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = pAnimating->m_pGameSceneNode->GetSkeletonInstance();
    return ServerAnimation::ControllerForSkeleton(pSkeleton);
}

static const char* GetSequenceName(const CBaseAnimating* pAnimating, HSequence hSequence) {
    auto pController = GetAnimationController(pAnimating);
    if (hSequence.m_Value == ServerAnimation::InvalidSequence)
        return "Not Found!";

    auto hModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    if (!hModel || !*hModel)
        return "No model!";
    return GetSequenceName(*hModel, hSequence);
}

const char* CBaseAnimating::Script_GetSequence() {
    HSequence hSequence = GetAnimationController(this)->GetSequence();
    if (hSequence.m_Value == ServerAnimation::InvalidSequence)
        return "";
    return ::GetSequenceName(this, hSequence);
}
