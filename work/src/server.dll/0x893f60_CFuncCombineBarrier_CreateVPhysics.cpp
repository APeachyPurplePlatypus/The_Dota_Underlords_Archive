// src: RTTI .?AVCFuncCombineBarrier@@ slot of CreateVPhysics.
#define GAME_DLL
#include "source2/server_func_brush.h"
#include "source2/server_collision_attribute_change.h"

void Server_CombineBarrierBuildPhysics(CFuncCombineBarrier* pSelf); // src: server.dll:0x894260

// guess: names, from the group the layer 17 belongs to in CollisionAttribute_SetGroup and what the two functions do with the layers
enum { COLLISION_GROUP_BARRIER = 2 };
enum { INTERACTION_LAYER_ORDINARY_GROUPS = 0x20000, INTERACTION_LAYER_BARRIER = 4 };
enum { SOLID_VPHYSICS_MODEL = 3, COLLISION_GROUP_WITHOUT_PROPERTY = 4 };

inline int CollisionGroupOf(CBaseEntity* pEntity) {
    if (!pEntity->GetCollisionProp())
        return COLLISION_GROUP_WITHOUT_PROPERTY;
    return pEntity->GetCollisionProp()->m_CollisionGroup;
}

// server.dll:0x893f60 (754 B)
bool CFuncCombineBarrier::CreateVPhysics() {
    CollisionProp_SetCollisionGroup(&m_Collision, COLLISION_GROUP_BARRIER);
    CollisionProp_SetSolidParams(&m_Collision, SOLID_VPHYSICS_MODEL, CollisionGroupOf(this), false);
    CollisionProp_RemoveInteractsAs(&m_Collision, INTERACTION_LAYER_ORDINARY_GROUPS);
    CollisionProp_AddInteractsWith(&m_Collision, INTERACTION_LAYER_ORDINARY_GROUPS);
    CollisionProp_AddInteractsAs(&m_Collision, INTERACTION_LAYER_BARRIER);
    Server_CombineBarrierBuildPhysics(this);
    return true;
}
