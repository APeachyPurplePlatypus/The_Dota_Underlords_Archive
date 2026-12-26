// src: RTTI CPhysicsPushedEntities (object server.dll:0x11f9700, public SDK physics_main.cpp `s_PushedEntities`)
//   atexit destructor of the global object   server.dll:0xc44410 (233 B, .text$yd)

#include "include/w175_physics_pushed.h"

// src: public SDK physics_main.cpp; 24-byte elements (allocation size, server.dll:0x799de)
struct CPhysicsPushedEntities::PhysicsPusherInfo_t {
    CBaseEntity* m_pEntity;
    Vector m_vecStartAbsOrigin;
};
static_assert(sizeof(CPhysicsPushedEntities::PhysicsPusherInfo_t) == 0x18, "PhysicsPusherInfo_t size");

static CPhysicsPushedEntities s_PushedEntities; // public SDK name
