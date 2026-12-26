// game/server/baseanimating.cpp
// src: vtable slot 134 of CBaseAnimating, which overrides CBaseEntity::Teleport (server.dll:0x7dab60)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/skeleton_post_graph_ik.h"
#include "source2/mathlib_vecmat.h"
#include "source2/mathlib/transform_simd.h"

extern const Vector g_vecZero; // src: server.dll:0x1134c90 (0, 0, 0); guess: name

inline void SetTransform(CTransform& transform, const Vector& vecOrigin, const QAngle& angles) { // guess: name
    Quaternion orientation;
    AngleQuaternion(RadianEuler(angles), orientation);
    transform.m_orientation.m_Value = _mm_setr_ps(orientation.x, orientation.y, orientation.z, orientation.w);
    transform.m_vPosition.m_Value = _mm_set_ps(0.0f, vecOrigin.z, vecOrigin.y, vecOrigin.x);
}

inline CBaseAnimatingController* GetAnimationController(CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// public Source SDK baseanimating.cpp CBaseAnimating::InitStepHeightAdjust
inline void ResetIK(CBaseAnimatingController* pController) { // guess: name
    CSkeletonInstance* pSkeleton = pController->m_pSkeletonInstance;
    if (pSkeleton->m_pIKSolver)
        pSkeleton->m_pIKSolver->Reset(pSkeleton->m_pIKContext, 1);

    pController->m_flIKGroundContactTime = 0.0f;
    pController->m_flIKGroundMinHeight = 0.0f;
    pController->m_flIKGroundMaxHeight = 0.0f;
    pController->m_flIkZAdjustAmount[0] = 0.0f;

    CBaseEntity* pOwner = pController->m_pSkeletonInstance ? static_cast<CBaseEntity*>(pController->m_pSkeletonInstance->m_pOwner) : nullptr;
    CGameSceneNode* pNode = pOwner->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    pController->m_flIkZAdjustAmount[4] = pNode->m_vecAbsOrigin.z;
    pController->m_flIkZAdjustAmount[2] = pNode->m_vecAbsOrigin.z;
    pController->m_flIkZAdjustAmount[3] = pController->m_flIkZAdjustAmount[1];
}

// server.dll:0x6f8ae0 (519 B)
void CBaseAnimating::Teleport(const Vector* pNewPosition, const QAngle* pNewAngles, const Vector* pNewVelocity) {
    CBaseModelEntity::Teleport(pNewPosition, pNewAngles, pNewVelocity);
    ResetIK(GetAnimationController(this));

    if (IsAnimatingModel()) {
        Vector vecOrigin = pNewPosition ? *pNewPosition : g_vecZero;
        QAngle angles = pNewAngles ? *pNewAngles : m_pGameSceneNode->GetAbsAngles();
        CTransform transform;
        SetTransform(transform, vecOrigin, angles);
        CAnimGraphInstanceRef pGraph(GetAnimationController(this)->m_pAnimGraphInstance);
        pGraph->GetEntityState()->SetWorldTransform(transform);
    }
}
