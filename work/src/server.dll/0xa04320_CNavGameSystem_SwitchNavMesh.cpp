// src: caller CNavGameSystem::ActiveSpawnGroupChanged (server.dll:0xa04400); callee server.dll:0x40a760
#include "../../include/source2/server_nav_gamesystem.h"
#include "../../include/source2/server_spawngroup_mgr.h"

// server.dll:0xa04320 (223 B)
void CNavGameSystem::SwitchNavMesh(const char* pszMapName, bool bIsDefaultGroup)
{
    SpawnGroupHandle_t hSpawnGroup = g_pSpawnGroupMgr->FindSpawnGroupHandleByName(pszMapName);
    if (hSpawnGroup == 0)
        return;
    int i = m_mapSpawnGroupNavMeshes.FindKey(hSpawnGroup);
    if (i != m_mapSpawnGroupNavMeshes.InvalidIndex())
        ActivateNavMesh(m_mapSpawnGroupNavMeshes[i], bIsDefaultGroup);
}
