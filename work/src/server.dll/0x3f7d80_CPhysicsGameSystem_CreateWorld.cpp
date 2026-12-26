// src: RTTI CPhysicsGameSystem / CPhysicsGameSystem::PhysicsWorld_t (vftable server.dll:0xe36eb8, stored into the inserted
//      element); string "SV GameInit" passed by the caller server.dll:0x3f6afc. guess: names of the functions and of the
//      default world variable.
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/interfaces/ivphysics2.h"
#include "../../include/source2/physics_game_system.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar sv_gravity;                              // src: server.dll:0x1285e90
extern IPhysicsSpawnGroupWorld* g_pDefaultPhysicsWorld; // src: server.dll:0x126e5d8

// guess: names; the two values that the function passes
enum PhysicsWorldType_t {
    PHYSICS_WORLD_MAIN = 2,
    PHYSICS_WORLD_SPAWN_GROUP = 10,
};

// server.dll:0x3f7d80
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
