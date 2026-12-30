// src: RTTI (.?AVC_FuncElectrifiedVolume@@, client.dll vtable slot 45);
//      mirrors server.dll:0x895200 CFuncElectrifiedVolume::CreateVPhysics.
// Reconstructed Source 2 client C_FuncElectrifiedVolume::CreateVPhysics (client.dll:0x7f7ca0, 185 B).

#include "source2/client_func_electrified_volume.h"
#include "source2/client_collision_attribute_change.h"

// guess: names matching server.dll:0x895200
enum { COLLISION_GROUP_BARRIER = 2 };
enum {
    INTERACTION_LAYER_BARRIER = 4,
    INTERACTION_LAYER_ORDINARY_GROUPS = 0x20000,
    INTERACTION_LAYER_ELECTRIFIED_MASK = 0x1a40000,
};

// client.dll:0x7f7ca0 (185 B)
bool C_FuncElectrifiedVolume::CreateVPhysics() {
    CollisionProp_SetCollisionGroup(&m_Collision, COLLISION_GROUP_BARRIER);
    CollisionProp_AddInteractsAs(&m_Collision, INTERACTION_LAYER_BARRIER);
    CollisionProp_RemoveInteractsAs(&m_Collision, INTERACTION_LAYER_ORDINARY_GROUPS);
    CollisionProp_AddInteractsWith(&m_Collision, INTERACTION_LAYER_ELECTRIFIED_MASK);
    return false;
}
