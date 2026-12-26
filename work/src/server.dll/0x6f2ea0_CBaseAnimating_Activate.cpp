// game/server/baseanimating.cpp
// src: vtable slot 9 of CBaseAnimating, which overrides CBaseEntity::Activate (server.dll:0x7d06f0); str "animgraph_update", "ai_disabled"
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/entity_world_transform.h"

void Server_WearableUpdateCollisionBounds(CCollisionProperty* pProp); // src: server.dll:0x806810 (name of server_econ_wearable.h)

extern ConVar animgraph_update; // src: server.dll:0x127b860; str "animgraph_update", "Update the animation graph"
extern ConVar ai_disabled;      // src: server.dll:0x1276f30; str "ai_disabled"

inline CBaseAnimatingController* GetAnimationController(CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline bool IsFrozenNPC(const CBaseEntity* pEntity) { return pEntity && pEntity->m_bIsNPC && ai_disabled.GetBool(); } // guess: name

inline void UpdateAnimGraph(CBaseAnimatingController* pController, float flTime) { // guess: name
    if (!pController->m_pAnimGraphInstance)
        return;
    const CSkeletonInstance* pSkeleton = pController->m_pSkeletonInstance;
    if (!animgraph_update.GetBool() || IsFrozenNPC(pSkeleton ? static_cast<const CBaseEntity*>(pSkeleton->m_pOwner) : nullptr))
        flTime = 0.0f;
    pController->m_pAnimGraphInstance->Update(flTime, true, gpGlobals->m_flTickInterval);
}

// server.dll:0x6f2ea0 (523 B)
void CBaseAnimating::Activate(int nActivateType) {
    CBaseModelEntity::Activate(nActivateType);
    Server_WearableUpdateCollisionBounds(&m_Collision);

    if (nActivateType != 0 || !IsAnimatingModel())
        return;

    CTransform transform;
    SetTransform(transform, m_pGameSceneNode->GetAbsOrigin(), m_pGameSceneNode->GetAbsAngles());
    {
        CAnimGraphInstanceRef pGraph(GetAnimationController(this)->m_pAnimGraphInstance);
        pGraph->GetEntityState()->SetWorldTransform(transform);
    }
    UpdateAnimGraph(GetAnimationController(this), CurTime());
}
