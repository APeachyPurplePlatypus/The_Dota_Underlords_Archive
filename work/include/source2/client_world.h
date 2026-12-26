#pragma once
// src: schema (work/schemas/client.dll.json: C_World sizeof 0x6e8 [0 fields])
//      RTTI (.?AVC_World@@ in client.dll:0x7a1670)
// Canonical Source 2 C_World header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class IWorldGlowSystem {
public:
    virtual void v00();
    virtual void v01();
    virtual void UnregisterEntity(uint32_t hEnt); // slot 2 (+0x10)
};

class C_World;

extern C_World* g_pClientWorld;                        // src: client.dll:0x118db58
extern IWorldGlowSystem* g_pWorldGlowSys;              // src: client.dll:0x10ab850
extern void World_BaseUpdateOnRemove(C_BaseEntity* p); // src: client.dll:0x7c56c0

class C_World : public C_BaseModelEntity {
public:
    void UpdateOnRemove(); // src: client.dll:0x7a1670
};
static_assert(sizeof(C_World) == 0x6e8, "C_World size");
