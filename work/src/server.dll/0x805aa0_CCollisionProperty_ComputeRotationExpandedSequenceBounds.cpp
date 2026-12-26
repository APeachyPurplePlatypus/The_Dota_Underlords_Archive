// src: public Source SDK game/shared/collisionproperty.cpp (later branches) CCollisionProperty::ComputeRotationExpandedSequenceBounds
#define GAME_DLL
#include "source2/collision_property_inlines.h"

// src: server.dll:0xb8e380, the box of a rotated box around the origin; public Source SDK mathlib.h RotateAABB
void RotateAABB(const matrix3x4_t& in1, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut, Vector& vecMaxsOut);

enum { MOVETYPE_VPHYSICS = 6 }; // public Source SDK public/const.h

inline CSkeletonAnimationController* GetControllerForAnim(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
}

inline void CCollisionProperty::ComputeOBBBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    bool bUseVPhysics = false;
    if (GetSolid() == SOLID_VPHYSICS && static_cast<CBaseEntity*>(m_pOuter)->m_MoveType == MOVETYPE_VPHYSICS) {
        // UNDONE: This may not be necessary any more.
        IPhysicsBody* pPhysics = VPhysicsGetObject(static_cast<CBaseEntity*>(m_pOuter));
        bUseVPhysics = pPhysics && pPhysics->IsAsleep();
    }
    ComputeCollisionSurroundingBox(bUseVPhysics, pVecWorldMins, pVecWorldMaxs);
}

// server.dll:0x805aa0 (557 B)
void CCollisionProperty::ComputeRotationExpandedSequenceBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    CBaseAnimating* pAnim = static_cast<CBaseEntity*>(m_pOuter)->GetBaseAnimating();
    if (!pAnim || !pAnim->GetModelPtr()) {
        ComputeOBBBounds(pVecWorldMins, pVecWorldMaxs);
        return;
    }

    Vector mins, maxs;
    GetControllerForAnim(pAnim)->ExtractBbox(mins, maxs);

    Vector vecWorldMins, vecWorldMaxs;
    const matrix3x4_t& mEntityToWorld = EntityToWorldTransform(pAnim->m_pGameSceneNode);
    RotateAABB(mEntityToWorld, mins, maxs, vecWorldMins, vecWorldMaxs);

    VectorMin(vecWorldMins, m_vecMins, vecWorldMins);
    VectorMax(vecWorldMaxs, m_vecMaxs, vecWorldMaxs);

    VectorAdd(vecWorldMins, GetCollisionOrigin(), *pVecWorldMins);
    VectorAdd(vecWorldMaxs, GetCollisionOrigin(), *pVecWorldMaxs);
}
