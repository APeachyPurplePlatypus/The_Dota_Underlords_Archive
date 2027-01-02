// src: guess - CRagdollPropAttached::VPhysicsUpdate calls this when m_bShouldDetach is set.
#define GAME_DLL
#include "source2/server_ragdoll_prop_attached.h"
#include "source2/server_entity_motion.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/collision_property_inlines.h"
#include "source2/physics_game_system.h"
#include "source2/ragdoll_shared.h"

// server.dll:0x8c6bb0 (693 B)
void Server_RagdollAttachedDetach(CRagdollPropAttached* ragdoll) {
    constexpr uint8_t moveTypeVPhysics = 6;
    constexpr uint8_t moveCollideDefault = 0;
    constexpr int detachedCollisionGroup = 5;
    constexpr float dampingScale = 0.02f;

    SceneNode_SetParent(ragdoll->m_CBodyComponent->m_pSceneNode, nullptr, CUtlStringToken(), nullptr);
    ragdoll->SetOwnerEntity(nullptr);
    SceneNode_SetAbsAngles(ragdoll->m_pGameSceneNode, vec3_angle);
    EntitySetMoveType(ragdoll, moveTypeVPhysics, moveCollideDefault);
    CollisionProp_AddFunctionMask(&ragdoll->m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);

    uint32_t spawnGroup = ragdoll->m_pEntity ? ragdoll->m_pEntity->m_nFlagsHigh : 0;
    auto* world = g_pPhysicsGameSystem->GetWorld(ragdoll->m_worldGroupId, spawnGroup)->m_pWorld;
    world->DestroyConstraint(ragdoll->m_pAttachConstraint);
    ragdoll->m_pAttachConstraint = nullptr;

    for (int i = 0; i < ragdoll->m_ragdoll.list.m_Size; ++i) {
        float linear, angular;
        RagdollElementObject(ragdoll->m_ragdoll, i)->GetDamping(&linear, &angular);
        linear *= dampingScale;
        angular *= dampingScale;
        // The shipped setter uses the linear value for both axes (server.dll:0x8c6d32, 0x8c6d3b).
        RagdollElementObject(ragdoll->m_ragdoll, i)->SetDamping(&linear, &linear);
    }
    CollisionProp_SetCollisionGroup(&ragdoll->m_Collision, detachedCollisionGroup);
}
