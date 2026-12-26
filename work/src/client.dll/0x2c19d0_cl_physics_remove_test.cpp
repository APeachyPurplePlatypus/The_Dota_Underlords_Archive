// src: console command that removes the test objects from the main physics world.
// The client copy of work/src/server.dll/0x4010f0_physics_remove_test.cpp (the class has 0x18 more bytes in front of the world map: CLIENT_DLL).
#define CLIENT_DLL
#include "../../include/source2/physics_game_system.h"
#include "../../include/source2/tier1/utlvector.h"

class CCommandContext;
class CCommand;

extern CUtlVector<void*> s_vecPhysicsTestObjects; // src: client.dll:0x114ca18; guess: name

// client.dll:0x2c19d0
void physics_remove_test(const CCommandContext&, const CCommand&) {
    CPhysicsGameSystem::PhysicsWorld_t* pMainWorld = g_pPhysicsGameSystem->FindSpawnGroupWorld(CUtlStringToken{ 0 });
    if (!pMainWorld || !pMainWorld->m_pWorld)
        return;

    IPhysicsSpawnGroupWorld* pWorld = pMainWorld->m_pWorld;
    for (void* pObject : s_vecPhysicsTestObjects)
        pWorld->VFunc_92(pObject);
    s_vecPhysicsTestObjects.Purge();
}
