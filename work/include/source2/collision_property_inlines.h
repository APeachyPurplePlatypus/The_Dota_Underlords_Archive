#pragma once
// The members of CCollisionProperty that the compiler expands into their callers, for both modules (a server source defines GAME_DLL).
// src: public Source SDK game/shared/collisionproperty.h and .cpp; the scale of the scene node is Source 2
//      (client.dll:0x833b90, server.dll:0x721740).
#ifdef GAME_DLL
#include "server_entities.h"
typedef CBaseEntity CollisionOuter_t;
#else
#include "client_gamemovement.h"
typedef C_BaseEntity CollisionOuter_t;
#endif
#include <math.h>
#include "game_physics_query.h"
#include "model_state_physics.h"
#include "mathlib/vector_inlines.h"

// public Source SDK public/const.h
enum { FSOLID_USE_TRIGGER_BOUNDS = 0x0002 };
enum { EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14, EFL_DIRTY_SPATIAL_PARTITION = 1 << 15 };
// public Source SDK public/const.h SurroundingBoundsType_t, with the last two values of the later branches
enum SurroundingBoundsType_t {
    USE_OBB_COLLISION_BOUNDS = 0,
    USE_BEST_COLLISION_BOUNDS,
    USE_HITBOXES,
    USE_SPECIFIED_BOUNDS,
    USE_GAME_CODE,
    USE_ROTATION_EXPANDED_BOUNDS,
    USE_COLLISION_BOUNDS_NEVER_VPHYSICS,
    USE_ROTATION_EXPANDED_SEQUENCE_BOUNDS,
};

bool operator==(const QAngle& a, const QAngle& b); // src: server.dll:0x0a3960, client.dll:0x08f040

// src: public Source SDK mathlib.h, vector.h
inline float FloatMakePositive(float f) { return fabsf(f); }
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }
inline void VectorMin(const Vector& a, const Vector& b, Vector& result) {
    result.x = fpmin(a.x, b.x);
    result.y = fpmin(a.y, b.y);
    result.z = fpmin(a.z, b.z);
}
inline void VectorMax(const Vector& a, const Vector& b, Vector& result) {
    result.x = fpmax(a.x, b.x);
    result.y = fpmax(a.y, b.y);
    result.z = fpmax(a.z, b.z);
}

extern QAngle vec3_angle; // src: server.dll:0x12557b0, client.dll:0x104a860 / 0x111d0c0

// src: public Source SDK CBaseEntity::IsEFlagSet
inline bool IsEFlagSet(const CollisionOuter_t* pEntity, int nEFlagMask) { return (pEntity->m_iEFlags & nEFlagMask) != 0; }

inline CGameSceneNode* CCollisionProperty::GetSceneNode() const { return static_cast<CollisionOuter_t*>(m_pOuter)->m_pGameSceneNode; }
inline const Vector& CCollisionProperty::GetCollisionOrigin() const { return GetSceneNode()->GetAbsOrigin(); }
inline const QAngle& CCollisionProperty::GetCollisionAngles() const { return GetSceneNode()->GetAbsAngles(); }

// src: public Source SDK CBaseEntity::EntityToWorldTransform. The client also refreshes the transform of a node with a render origin
//      (client.dll:0x7c6220, 0x88d240)
inline const matrix3x4_t& EntityToWorldTransform(CGameSceneNode* pNode) {
#ifdef GAME_DLL
    pNode->UpdateWorldSpace();
#else
    if (pNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pNode->m_vRenderOrigin) != vec3_origin)
        pNode->UpdateWorldTransform();
#endif
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

inline void CCollisionProperty::NormalizedToCollisionSpace(const Vector& in, Vector* pResult) const {
    pResult->x = m_vecMins.x + (m_vecMaxs.x - m_vecMins.x) * in.x;
    pResult->y = m_vecMins.y + (m_vecMaxs.y - m_vecMins.y) * in.y;
    pResult->z = m_vecMins.z + (m_vecMaxs.z - m_vecMins.z) * in.z;
}

inline void CCollisionProperty::WorldSpaceTriggerBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) const {
    WorldSpaceAABB(pVecWorldMins, pVecWorldMaxs);
    if (!IsSolidFlagSet(FSOLID_USE_TRIGGER_BOUNDS))
        return;

    // Don't bloat below, we don't want to trigger it with our heads
    pVecWorldMins->x -= m_triggerBloat;
    pVecWorldMins->y -= m_triggerBloat;

    pVecWorldMaxs->x += m_triggerBloat;
    pVecWorldMaxs->y += m_triggerBloat;
    pVecWorldMaxs->z += (float)m_triggerBloat * 0.5f;
}

// src: public Source SDK CBaseEntity::VPhysicsGetObject over the aggregate of the model state
inline IPhysAggregateInstance* VPhysicsGetAggregate(CollisionOuter_t* pEntity) { // guess: name
    if (!pEntity->m_CBodyComponent)
        return nullptr;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_modelState.m_pVPhysicsAggregate : nullptr;
}
inline IPhysicsBody* VPhysicsGetObject(CollisionOuter_t* pEntity) {
    IPhysAggregateInstance* pAggregate = VPhysicsGetAggregate(pEntity);
    if (pAggregate && pAggregate->GetPartCount() > 0)
        return pAggregate->GetPart(0);
    return nullptr;
}
