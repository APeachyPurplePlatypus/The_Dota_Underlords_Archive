// src: vtable of CDynamicProp slot 226; schema names of the members. A prop that holds its animation goes on when the playback rate changes.
#include "source2/server_devtest.h"
#include "source2/server_animating_controller.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

static inline CBaseAnimatingController* GetAnimationController(const CBaseAnimating* pAnimating) { // guess: name
    CSkeletonInstance* pSkeleton = pAnimating->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// server.dll:0x71a5a0 (290 B)
void CDynamicProp::OnPlaybackRateChanged() {
    if (!m_bIsHoldingAnimation)
        return;
    if (GetAnimationController(this)->GetPlaybackRate() < 0.0f)
        m_iTransitionDirection = -1;
    else if (GetAnimationController(this)->GetPlaybackRate() > 0.0f)
        m_iTransitionDirection = 1;
    SetAnimTime(CurTime(), 3);
    Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
}
