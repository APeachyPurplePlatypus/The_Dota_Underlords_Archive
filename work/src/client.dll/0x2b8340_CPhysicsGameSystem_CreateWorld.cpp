// src: RTTI CPhysicsGameSystem / CPhysicsGameSystem::PhysicsWorld_t (vftable client.dll:0xd79b20, stored into the inserted
//      element); the server twin is server.dll:0x3f7d80. guess: names of the functions and of the
//      default world variable.
#define CLIENT_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/interfaces/ivphysics2.h"
#include "../../include/source2/physics_game_system.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar sv_gravity;                              // src: client.dll:0x1173640
extern IPhysicsSpawnGroupWorld* g_pDefaultPhysicsWorld; // src: client.dll:0x1142060

// guess: names; the two values that the function passes
enum PhysicsWorldType_t {
    PHYSICS_WORLD_MAIN = 1,
    PHYSICS_WORLD_SPAWN_GROUP = 9,
};

// client.dll:0x2b8340
CPhysicsGameSystem::PhysicsWorld_t* CPhysicsGameSystem::CreateSpawnGroupWorld(CUtlStringToken hSpawnGroup, const char* pszName) {
    IPhysicsSpawnGroupWorld* pWorld = static_cast<IPhysicsSpawnGroupWorld*>(
        g_pPhysics2->CreatePhysicsWorld(hSpawnGroup.m_nHashCode == 0 ? PHYSICS_WORLD_MAIN : PHYSICS_WORLD_SPAWN_GROUP));
    pWorld->SetEventListener(this);
    pWorld->SetGravity(Vector(0.0f, 0.0f, -sv_gravity.GetFloat()));
    if (hSpawnGroup.m_nHashCode == 0)
        g_pDefaultPhysicsWorld = pWorld;
    pWorld->SetDebugName(pszName);

    return &m_mapSpawnGroupWorlds[m_mapSpawnGroupWorlds.InsertWithDupes(hSpawnGroup, PhysicsWorld_t(pWorld))];
}
