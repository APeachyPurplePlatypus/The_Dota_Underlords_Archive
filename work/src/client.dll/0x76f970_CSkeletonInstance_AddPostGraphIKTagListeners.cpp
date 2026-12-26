// src: str "IPostGraphIKTag::MyTypeID", "IPostGraphIKChainBlendTag::MyTypeID";
//      client.dll:0x76f970 (581 B, 8-chunk CHAININFO), twin of server.dll:0x78a950;
//      callbacks OnPostGraphIKTag / OnPostGraphIKChainBlendTag are in 0x7757b0_CSkeletonInstance_PostGraphIKTags.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_devtest_hierarchy.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/skeleton_post_graph_ik.h"

static inline IHierarchyAnimController* GetAnimationController(C_BaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<IHierarchyAnimController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// guess: name
static inline CAnimGraphSaveableInstance* GetAnimGraphInstance(C_BaseAnimating* pAnimating) {
    IHierarchyAnimController* pController = GetAnimationController(pAnimating);
    return pController ? static_cast<CAnimGraphSaveableInstance*>(pController->m_pAnimGraph) : nullptr;
}

// client.dll:0x76f970 (581 B, 8 chunks)
void CSkeletonInstance::AddPostGraphIKTagListeners() {
    C_BaseEntity* pOwner = static_cast<C_BaseEntity*>(m_pOwner);
    if (!pOwner)
        return;
    C_BaseAnimating* pAnimating = pOwner->GetBaseAnimating();
    if (!pAnimating)
        return;
    CAnimGraphInstanceRef pGraph(GetAnimGraphInstance(pAnimating));
    if (!pGraph)
        return;

    m_PostGraphIKTagListener.Register(pGraph.Get(), this, &CSkeletonInstance::OnPostGraphIKTag);
    m_PostGraphIKChainBlendTagListener.Register(pGraph.Get(), this, &CSkeletonInstance::OnPostGraphIKChainBlendTag);
}
