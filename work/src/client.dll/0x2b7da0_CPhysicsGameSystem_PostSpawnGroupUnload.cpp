// client.dll:0x2b7da0 (292 B): CPhysicsGameSystem::PostSpawnGroupUnload
// src: str "%s:  CPhysicsGameSystem::PostSpawnGroupUnload(%s: %s)\n", RTTI CPhysicsGameSystem (vtable slot 17)
#define CLIENT_DLL
#include "source2/physics_game_system.h"
#include "source2/spawngroup_handle.h"
#include "source2/tier1/utlstring.h"

extern int LOG_PHYSICS_SYS; // src: client.dll:0x112cb08

void CPhysicsGameSystem::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& event) {
    if (event.m_sSpawnGroupName.IsEmpty() || !event.m_sLandmarkName.IsEmpty())
        return;

    LoggingSystem_IsChannelEnabled(LOG_PHYSICS_SYS, LS_MESSAGE)
        ? LoggingSystem_Log(LOG_PHYSICS_SYS, LS_MESSAGE, "%s:  CPhysicsGameSystem::PostSpawnGroupUnload(%s: %s)\n", "CL",
                            SpawnGroupHandleToString(event.m_hSpawnGroup).Get(), event.m_sSpawnGroupName.Get())
        : 0;

    DestroySpawnGroupPhysics(event.m_hSpawnGroup);
}
