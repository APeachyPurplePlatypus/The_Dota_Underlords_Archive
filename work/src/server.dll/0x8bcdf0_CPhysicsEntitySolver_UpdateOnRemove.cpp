// src: public Source SDK game/server/physics.cpp CPhysicsEntitySolver::UpdateOnRemove.
#define GAME_DLL
#include "source2/server_physics_entity_solver.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_handle_lookup.h"

void PhysEnableEntityCollisions(CBaseEntity* pEntity0, CBaseEntity* pEntity1); // server.dll:0x8cdc60

// server.dll:0x8bcdf0 (835 B)
void CPhysicsEntitySolver::UpdateOnRemove() {
    CBaseEntity* pEntity = EntityInstanceFromHandle(g_pEntityList, m_hMovingEntity);
    CBaseEntity* pPhysics = EntityInstanceFromHandle(g_pEntityList, m_hPhysicsBlocker);
    if (pEntity && pPhysics)
        PhysEnableEntityCollisions(pEntity, pPhysics);
    if (pPhysics && pPhysics->GetCollisionProp()) {
        CollisionProp_SetCollisionGroup(pPhysics->GetCollisionProp(), m_savedCollisionGroup);
        CollisionProp_SetInteractsAs(pPhysics->GetCollisionProp(), 0);
        CollisionProp_AddInteractsAs(pPhysics->GetCollisionProp(), m_savedInteractsAsMask);
    }
    CBaseEntity::UpdateOnRemove();
}
