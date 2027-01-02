#define GAME_DLL
#include "source2/collision_property_inlines.h"
#include "source2/navlib_volumes.h"

static CBaseEntity* CollisionOwner(CCollisionProperty& collision) {
    return static_cast<CBaseEntity*>(collision.m_pOuter);
}

static CSkeletonInstance* AnimatingSkeleton(CCollisionProperty& collision) {
    return static_cast<CSkeletonInstance*>(CollisionOwner(collision)->GetBaseAnimating()->m_pGameSceneNode->GetSkeletonForAnim());
}

static void DirtySurroundingBounds(CCollisionProperty& collision) {
    constexpr unsigned dirtyTransmitFlags = 0x60;
    if (CollisionOwner(collision)->IsWorld())
        return;

    CollisionOwner(collision)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    collision.MarkPartitionHandleDirty();
    CollisionOwner(collision)->m_NetworkTransmitComponent.m_nTransmitFlags |= dirtyTransmitFlags;
}

static void UseCollisionBounds(CCollisionProperty& collision) {
    constexpr int HIERARCHY_BONE_MERGE = 1; // src: schema HierarchyType_t
    if (CollisionOwner(collision)->GetBaseAnimating() && AnimatingSkeleton(collision) &&
        AnimatingSkeleton(collision)->m_nHierarchyType == HIERARCHY_BONE_MERGE)
        return;

    if (collision.m_nSurroundType != USE_COLLISION_BOUNDS_NEVER_VPHYSICS) {
        collision.NetworkStateChanged(offsetof(CCollisionProperty, m_nSurroundType), -1, ChangeAccessorFieldPathIndex_t());
        collision.m_nSurroundType = USE_COLLISION_BOUNDS_NEVER_VPHYSICS;
    }
    DirtySurroundingBounds(collision);
}

// src: guess - server.dll:0x8c2bc0 converts the physics aggregate's world bounds to collision bounds relative to the ragdoll.
void CRagdollProp::SetupRagdollCollisions() {
    const AABB_t bounds = VPhysicsGetAggregate(this)->GetWorldBounds();
    const Vector& origin = m_Collision.GetCollisionOrigin();
    UseCollisionBounds(m_Collision);
    m_Collision.SetCollisionBounds(bounds.m_vMinBounds - origin, bounds.m_vMaxBounds - origin);
    DirtySurroundingBounds(m_Collision);
}
