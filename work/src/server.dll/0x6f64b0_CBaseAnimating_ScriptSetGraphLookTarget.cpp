// game/server/baseanimating.cpp
// src: str "ScriptSetGraphLookTarget", "Pass the desired look target in world space to the graph" (script binding, server.dll:0x426aa3)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/client_anim_graph_save_restore_ops.h"

inline CBaseAnimatingController* GetAnimationController(CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// server.dll:0x6f64b0 (153 B)
void CBaseAnimating::ScriptSetGraphLookTarget(Vector vValue) {
    if (!IsAnimatingModel())
        return;
    CAnimGraphInstanceRef pGraph(GetAnimationController(this)->m_pAnimGraphInstance);
    pGraph->GetEntityState()->SetLookTarget(vValue);
}
