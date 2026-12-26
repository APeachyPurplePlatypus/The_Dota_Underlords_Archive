#pragma once
// An object held by a CPhysMagnet.
// src: schema magnetted_objects_t (0x10, hEntity +0x08); data description server.dll:0x07a940; RTTI CUtlVectorDataOps<CUtlVector<
//      magnetted_objects_t>>; public SDK physobj.h for pConstraint (not a schema field).
#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"

class CBaseEntity;
class IPhysicsConstraint;
struct datamap_t;

struct magnetted_objects_t {
    static datamap_t m_DataMap;

    IPhysicsConstraint* pConstraint; // +0x00 (public SDK name; not set in a new element, server.dll:0x445230)
    CHandle<CBaseEntity> hEntity;    // +0x08
};
static_assert(offsetof(magnetted_objects_t, hEntity) == 0x08, "magnetted_objects_t::hEntity");
static_assert(sizeof(magnetted_objects_t) == 0x10, "magnetted_objects_t size");
