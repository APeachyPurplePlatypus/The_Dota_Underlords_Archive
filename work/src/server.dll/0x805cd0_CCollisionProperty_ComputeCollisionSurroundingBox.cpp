// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::ComputeCollisionSurroundingBox, ComputeVPhysicsSurroundingBox
#define GAME_DLL
#include "source2/collision_property_inlines.h"
#include "source2/navlib_volumes.h"

inline void CCollisionProperty::ComputeVPhysicsSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    bool bSetBounds = false;
    IPhysAggregateInstance* pPhysics = VPhysicsGetAggregate(static_cast<CBaseEntity*>(m_pOuter));
    if (pPhysics) {
        AABB_t bounds = pPhysics->GetWorldBounds();
        *pVecWorldMins = bounds.m_vMinBounds;
        *pVecWorldMaxs = bounds.m_vMaxBounds;
        bSetBounds = true;
    }

    if (!bSetBounds) {
        *pVecWorldMins = GetCollisionOrigin();
        *pVecWorldMaxs = *pVecWorldMins;
    }

    // Also, lets expand for the trigger bounds also
    if (IsSolidFlagSet(FSOLID_USE_TRIGGER_BOUNDS)) {
        Vector vecWorldTriggerMins, vecWorldTriggerMaxs;
        WorldSpaceTriggerBounds(&vecWorldTriggerMins, &vecWorldTriggerMaxs);
        VectorMin(vecWorldTriggerMins, *pVecWorldMins, *pVecWorldMins);
        VectorMax(vecWorldTriggerMaxs, *pVecWorldMaxs, *pVecWorldMaxs);
    }
}

// server.dll:0x805cd0 (564 B)
void CCollisionProperty::ComputeCollisionSurroundingBox(bool bUseVPhysics, Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    if (bUseVPhysics) {
        ComputeVPhysicsSurroundingBox(pVecWorldMins, pVecWorldMaxs);
    } else {
        // Will expand the bounds for rotation
        WorldSpaceTriggerBounds(pVecWorldMins, pVecWorldMaxs);
    }
}
