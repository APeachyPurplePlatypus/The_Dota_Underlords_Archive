// src: str "InputSetPlaybackRate" @ client.dll:0xe23628 (C_BaseAnimating data description 0x5e4c1a)
//      disasm client.dll:0x5df580 (83 B)
//      reads client_entities.h, variant.h 100% read-only.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/variant.h"

// client.dll:0x5df580 (83 B): C_BaseAnimating::InputSetPlaybackRate
void C_BaseAnimating_InputSetPlaybackRate(C_BaseAnimating* pEnt, inputdata_t& inputdata) {
    float flRate = (inputdata.value.m_type == FIELD_FLOAT64)
        ? static_cast<float>(inputdata.value.m_dValue)
        : inputdata.value.m_flValue;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(
        pEnt->m_pGameSceneNode->GetSkeletonForAnim());
    CSkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    pController->SetPlaybackRate(flRate);
}
