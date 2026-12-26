// src: called in client.dll:0x832ed0 and 0x833180; server twin server.dll:0x803be0
#include "source2/client_collision_attribute_change.h"
#include "source2/client_gamemovement.h"
#include "source2/game_physics_query.h"
#include "source2/model_state_physics.h"

const uint64_t LAYER_SOLID_ONLY = 0x400; // guess: name

// guess: name
inline uint64_t AggregateLayers(IPhysAggregateInstance* pAggregate) {
    RnCollisionAttr_t attr;
    uint64_t nLayers = pAggregate->GetCollisionAttr(attr);
    if ((nLayers & LAYER_SOLID_ONLY) && attr.m_nCollisionGroup != 3)
        nLayers &= ~LAYER_SOLID_ONLY;
    return nLayers;
}

// client.dll:0x832a80 (209 B)
// guess: name; builds the physics of the entity's model and takes over the layers of its shapes
IPhysAggregateInstance* BodyComponent_SetupPhysics(C_BaseEntity::CBodyComponentPtr* pBodyComponent, C_BaseEntity* pEntity) {
    if (!pBodyComponent)
        return nullptr;

    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    pSkeleton->m_modelState.DoSetupPhysics(pSkeleton);
    IPhysAggregateInstance* pAggregate = pSkeleton->m_modelState.m_pVPhysicsAggregate;
    if (!pAggregate || pAggregate->GetPartCount() <= 0)
        return nullptr;

    CollisionProp_AddInteractsAs(pEntity->GetCollisionProp(), AggregateLayers(pAggregate));
    return pAggregate;
}
