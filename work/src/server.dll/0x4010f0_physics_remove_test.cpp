// src: str "physics_remove_test" (dyninit server.dll:0x57970), "remove test object"
// server.dll:0x4010f0 (310 B): the console command removes the test objects from the main physics world.
#include "../../include/source2/physics_game_system.h"
#include "../../include/source2/tier1/utlvector.h"

class CCommandContext;
class CCommand;

extern CUtlVector<void*> s_vecPhysicsTestObjects; // src: server.dll:0x1278c38, filled by "physics_add_test"; guess: name

// server.dll:0x4010f0
void physics_remove_test(const CCommandContext&, const CCommand&) {
    CPhysicsGameSystem::PhysicsWorld_t* pMainWorld = g_pPhysicsGameSystem->FindSpawnGroupWorld(CUtlStringToken{ 0 });
    if (!pMainWorld || !pMainWorld->m_pWorld)
        return;

    IPhysicsSpawnGroupWorld* pWorld = pMainWorld->m_pWorld;
    for (void* pObject : s_vecPhysicsTestObjects)
        pWorld->VFunc_92(pObject);
    s_vecPhysicsTestObjects.Purge();
}
