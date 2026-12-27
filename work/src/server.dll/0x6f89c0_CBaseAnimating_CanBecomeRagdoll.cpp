// src: public Source SDK game/server/baseanimating.cpp, CBaseAnimating::CanBecomeRagdoll.
// server.dll:0x6f89c0 (148 B), CBaseAnimating slot 249.
#include "source2/server_entities.h"
#include "source2/studio_animation.h"

bool CBaseAnimating::CanBecomeRagdoll() {
    constexpr int ACT_DIERAGDOLL = 24;
    constexpr int ACTIVITY_NOT_AVAILABLE = -1;
    constexpr unsigned FL_TRANSRAGDOLL = 1u << 29;

    CSkeletonInstance* skeleton = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* controller = skeleton ? skeleton->m_pAnimationController : nullptr;
    CStudioHdr** modelHandle = static_cast<CStudioHdr**>(controller->m_pSkeletonInstance->m_modelState.m_hModel);
    CStudioHdr* model = modelHandle ? *modelHandle : nullptr;
    if (!model)
        return false;

    HSequence sequence = SelectWeightedSequence(model, ACT_DIERAGDOLL, controller->GetSequence());
    return sequence.m_Value != ACTIVITY_NOT_AVAILABLE && !(m_fFlags & FL_TRANSRAGDOLL);
}
