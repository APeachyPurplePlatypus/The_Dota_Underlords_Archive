// src: disasm (server.dll:0x7b5ee0), callers 0x7e3950, 0x7e3c80, 0x7e4080; same transform code as CBaseAnimating::Activate (0x6f2ea0)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/entity_world_transform.h"
#include "source2/server_entity_component.h"
#include "include/animgraph_job_item.h"

inline CBaseAnimatingController* GetAnimationController(CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// guess: name. True when something is attached to the entity
inline bool HasChildren(const CBaseEntity* pEntity) {
    CBodyComponentServer* pBody = GetBodyComponent(pEntity->m_pEntity);
    return pBody && pBody->m_pSceneNode->m_pChild;
}

// server.dll:0x7b5ee0 (478 B)
void AnimGraphJobItem_t::Process() {
    if (!HasChildren(m_pEntity))
        return;

    CTransform transform;
    SetTransform(transform, m_pEntity->m_pGameSceneNode->GetAbsOrigin(), m_pEntity->m_pGameSceneNode->GetAbsAngles());
    {
        CAnimGraphInstanceRef pGraph(GetAnimationController(m_pEntity)->m_pAnimGraphInstance);
        pGraph->GetEntityState()->SetWorldTransform(transform);
    }
    CAnimGraphInstanceRef pGraph(GetAnimationController(m_pEntity)->m_pAnimGraphInstance);
    pGraph->Refresh(0, 0, 255);
}
