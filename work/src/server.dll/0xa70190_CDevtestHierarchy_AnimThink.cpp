// src: RTTI (.?AVCDevtestHierarchy@@ in server.dll);
//      reuses work/include/source2/server_devtest.h, server_think_context.h read-only;
//      callees: 0x6f3670 CBaseAnimating::StudioFrameAdvance, 0x3a5ac0 EntitySetNextThink,
//      CGameSceneNode::GetSkeletonForAnim (+0x48), CSkeletonInstance::m_pAnimationController (+0x3c0),
//      CSkeletonAnimationController::DispatchAnimEvents (+0x68), gpGlobals (0x125e630).
//      The function name is inferred from the context: 0x9009f053 is the hash of "AnimationThink".
#include "../../include/source2/server_devtest.h"
#include "../../include/source2/server_think_context.h"

extern void BaseAnimating_StudioFrameAdvance(CBaseAnimating* pEnt); // src: server.dll:0x6f3670

static inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0xa70190 (153 B)
void CDevtestHierarchy::AnimationThink() {
    BaseAnimating_StudioFrameAdvance(this);

    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    ISkeletonAnimationController* pAnimCtrl = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    pAnimCtrl->DispatchAnimEvents(m_flAnimTime, nullptr);

    ThinkContextHash_t context;
    context.m_nHashCode = 0x9009f053u;
    EntitySetNextThink(this, CurTime() + gpGlobals->m_flTickInterval, context);
}
