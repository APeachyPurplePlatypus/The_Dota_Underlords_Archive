// src: public Source SDK game/shared/collisionproperty.cpp (later branches) CCollisionProperty::ComputeRotationExpandedSequenceBounds
#include "source2/collision_property_inlines.h"

// src: client.dll:0xadc4a0, the box of a rotated box around the origin; public Source SDK mathlib.h RotateAABB
void RotateAABB(const matrix3x4_t& in1, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut, Vector& vecMaxsOut);

enum { MOVETYPE_VPHYSICS = 6 }; // public Source SDK public/const.h

inline CSkeletonAnimationController* GetControllerForAnim(C_BaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController) : nullptr;
}

inline void CCollisionProperty::ComputeOBBBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    bool bUseVPhysics = false;
    if (GetSolid() == SOLID_VPHYSICS && static_cast<C_BaseEntity*>(m_pOuter)->m_MoveType == MOVETYPE_VPHYSICS) {
        // UNDONE: This may not be necessary any more.
        IPhysicsBody* pPhysics = VPhysicsGetObject(static_cast<C_BaseEntity*>(m_pOuter));
        bUseVPhysics = pPhysics && pPhysics->IsAsleep();
    }
    ComputeCollisionSurroundingBox(bUseVPhysics, pVecWorldMins, pVecWorldMaxs);
}

// client.dll:0x833ce0 (589 B)
void CCollisionProperty::ComputeRotationExpandedSequenceBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    C_BaseAnimating* pAnim = static_cast<C_BaseEntity*>(m_pOuter)->GetBaseAnimating();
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
