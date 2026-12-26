// The world of the first spawn group that has one.
// src: server.dll:0x3f81b0, client.dll:0x2b8770

#include "../../include/source2/physics_game_system.h"

IVPhysics2World* GetFirstPhysicsWorld() {
    CPhysicsGameSystem* pPhysics = g_pPhysicsGameSystem;
    FOR_EACH_MAP(pPhysics->m_mapSpawnGroups, i) {
        if (pPhysics->m_mapSpawnGroups[i].m_pWorld) {
            return pPhysics->m_mapSpawnGroups[i].m_pWorld;
        }
    }
    return nullptr;
}
