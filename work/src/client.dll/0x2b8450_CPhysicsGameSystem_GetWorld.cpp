// src: RTTI CPhysicsGameSystem. GetWorld is inferred from the world lookup and creation.
#define CLIENT_DLL
#include "source2/client_soundscape_system.h"
#include "source2/physics_game_system.h"
#include "source2/spawngroup_handle.h"

CPhysicsGameSystem::PhysicsWorld_t* CPhysicsGameSystem::GetWorld(WorldGroupId_t worldGroupId, uint32_t hSpawnGroup) {
    int index = m_mapSpawnGroupWorlds.FindKey(worldGroupId);
    if (index == m_mapSpawnGroupWorlds.InvalidIndex()) {
        CUtlString debugName;
        if (hSpawnGroup) {
            debugName = SpawnGroupHandleToString(hSpawnGroup);
            const char* groupName = g_pMapSpawnGroupNames->GetSpawnGroupName(hSpawnGroup);
            if (groupName && *groupName) {
                debugName += ", ";
                debugName += groupName;
            }
        } else {
            debugName = "CL";
        }
        return CreateSpawnGroupWorld(worldGroupId, debugName.Get());
    }
    return &m_mapSpawnGroupWorlds[index];
}
