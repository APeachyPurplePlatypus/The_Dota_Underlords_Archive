#pragma once

#include "server_entities.h"
#include "studio_animation.h"

namespace ServerAnimation {
constexpr int InvalidSequence = -1;
enum class SequenceMode { Set = 0, Reset = 1 };

static CSkeletonAnimationController* ControllerForSkeleton(CSkeletonInstance* skeleton) {
    return skeleton ? skeleton->m_pAnimationController : nullptr;
}

static HSequence LookupModelSequence(const CSkeletonAnimationController* controller, const char* name) {
    auto model = static_cast<CStudioHdr**>(controller->m_pSkeletonInstance->m_modelState.m_hModel);
    if (!model || !*model)
        return HSequence(InvalidSequence);
    return LookupSequence(*model, name);
}

}
