// src: public Source SDK baseanimating.cpp (CBaseAnimating::GetSequenceGroundSpeed)
// server.dll:0x6f69c0 (219 B)

#include "source2/server_entities.h"
#include "source2/server_animating_controller.h"
#include "source2/studio_hdr.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/mathlib/vector_inlines.h"

static inline float GetSequenceGroundSpeed(ISkeletonAnimationController* pController, CStudioHdr* pStudioHdr, HSequence hSequence)
{
    if (!pStudioHdr || !pStudioHdr->IsValidSequence(hSequence))
    {
        return 0.0f;
    }

    Vector vecDelta;
    float flTime = g_pAnimationSystem->EvaluateSequenceCycleRate(pStudioHdr, hSequence.m_Value, pController->m_flPoseParameter, &vecDelta);
    if (flTime > 0.0f)
    {
        return vecDelta.Length() / flTime;
    }

    return 0.0f;
}

float CBaseAnimating::GetSequenceGroundSpeed(HSequence hSequence)
{
    CSkeletonInstance* pSkeleton = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    CStudioHdr** hModel = reinterpret_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    CStudioHdr* pStudioHdr = hModel ? *hModel : nullptr;
    return ::GetSequenceGroundSpeed(pController, pStudioHdr, hSequence);
}
