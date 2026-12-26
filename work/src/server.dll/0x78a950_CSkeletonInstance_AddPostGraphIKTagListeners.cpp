// src: str "IPostGraphIKTag::MyTypeID", "IPostGraphIKChainBlendTag::MyTypeID"; the callbacks are in 0x78eec0_CSkeletonInstance_PostGraphIKTags.cpp
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/skeleton_post_graph_ik.h"

inline CBaseAnimatingController* GetAnimationController(CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// guess: name
inline CAnimGraphSaveableInstance* GetAnimGraphInstance(CBaseAnimating* pAnimating) {
    CBaseAnimatingController* pController = GetAnimationController(pAnimating);
    return pController ? pController->m_pAnimGraphInstance : nullptr;
}

// server.dll:0x78a950
void CSkeletonInstance::AddPostGraphIKTagListeners() {
    CBaseEntity* pOwner = static_cast<CBaseEntity*>(m_pOwner);
    if (!pOwner)
        return;
    CBaseAnimating* pAnimating = pOwner->GetBaseAnimating();
    if (!pAnimating)
        return;
    CAnimGraphInstanceRef pGraph(GetAnimGraphInstance(pAnimating));
    if (!pGraph)
        return;

    m_PostGraphIKTagListener.Register(pGraph.Get(), this, &CSkeletonInstance::OnPostGraphIKTag);
    m_PostGraphIKChainBlendTagListener.Register(pGraph.Get(), this, &CSkeletonInstance::OnPostGraphIKChainBlendTag);
}
