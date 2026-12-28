// src: function table entry "SetDebrisThink" of the data description of CRagdollProp (server.dll:0x8bd640);
// public SDK physics_prop_ragdoll.cpp CRagdollProp::SetDebrisThink: SetCollisionGroup( COLLISION_GROUP_DEBRIS )
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"

enum { COLLISION_GROUP_DEBRIS = 5 }; // guess: the number in Source 2

// server.dll:0x8c1cb0 (257 B)
void CRagdollProp::SetDebrisThink() {
    CollisionProp_SetCollisionGroup(&m_Collision, COLLISION_GROUP_DEBRIS);
}
