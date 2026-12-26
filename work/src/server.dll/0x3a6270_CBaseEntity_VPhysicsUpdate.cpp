// src: public Source SDK game/server/baseentity.cpp CBaseEntity::VPhysicsUpdate.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_physics_object.h"

enum { MOVETYPE_VPHYSICS = 6, MOVETYPE_PUSH = 7 };
enum { COLLISION_GROUP_5 = 5, COLLISION_GROUP_6 = 6 };

// server.dll:0x7d71c0 (133 B)
void CBaseEntity::PhysicsRelinkChildren(float dt) {
    for (CBaseEntity* pChild = FirstMoveChild(); pChild; pChild = pChild->NextMovePeer()) {
        // Update their physics shadows. No child should have the move type VPHYSICS.
        if (pChild->m_MoveType != MOVETYPE_VPHYSICS)
            pChild->UpdatePhysicsShadowToCurrentPosition(dt);
        if (pChild->FirstMoveChild())
            pChild->PhysicsRelinkChildren(dt);
    }
}

// server.dll:0x3a6270 (526 B)
void CBaseEntity::VPhysicsUpdate(IPhysicsObjectBody* pPhysics) {
    switch (m_MoveType) {
    case MOVETYPE_VPHYSICS:
        if (pPhysics->IsAsleep() && GetCollisionProp() && GetCollisionProp()->m_CollisionGroup == COLLISION_GROUP_6)
            CollisionProp_SetCollisionGroup(GetCollisionProp(), COLLISION_GROUP_5);
        PhysicsRelinkChildren(gpGlobals->m_flFrameTime);
        break;
    case MOVETYPE_PUSH:
        VPhysicsUpdatePusher(pPhysics);
        break;
    }
}
