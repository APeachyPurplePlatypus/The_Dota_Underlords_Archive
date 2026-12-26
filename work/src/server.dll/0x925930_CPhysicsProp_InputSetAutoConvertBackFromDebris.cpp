// src: data description of CPhysicsProp (server.dll:0x9231c0), input "SetAutoConvertBackFromDebris".
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/variant.h"

// src: public Source SDK const.h COLLISION_GROUP_*; guess: names, the two groups are swapped here and the member says "debris"
enum { COLLISION_GROUP_PROP = 25, COLLISION_GROUP_PROP_DEBRIS = 26 };

// server.dll:0x925930 (352 B)
void CPhysicsProp::InputSetAutoConvertBackFromDebris(inputdata_t& inputdata) {
    m_bShouldAutoConvertBackFromDebris = inputdata.value.m_bValue;

    if (!m_bAwake && GetCollisionProp() && GetCollisionProp()->m_CollisionGroup == COLLISION_GROUP_PROP_DEBRIS && PropSlot262())
        CollisionProp_SetCollisionGroup(GetCollisionProp(), COLLISION_GROUP_PROP);
}
