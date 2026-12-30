// src: str "InputSetPlaybackRate" and "SetPlaybackRate" in the server data description
// at 0x6f1c36, registered with the handler at 0x721f50 by 0x6f1c52.
#include "source2/server_entities.h"
#include "source2/variant.h"

void CBaseAnimating_InputSetPlaybackRate(CBaseAnimating* pEntity, inputdata_t& inputdata)
{
    float flRate = inputdata.value.m_type == FIELD_FLOAT64
        ? static_cast<float>(inputdata.value.m_dValue)
        : inputdata.value.m_flValue;

    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(
        pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    CSkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    pController->SetPlaybackRate(flRate);
}
