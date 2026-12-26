// src: guess - checks whether a spawn group's description has m_nFlags70 == 0 (server.dll:0x790a00, 196 B).
//      Uses server_spawngroup_mgr.h (CSpawnGroupMgrGameSystem::FindSpawnGroup) and client_fake_spawn_group.h (CSpawnGroupDesc).

#include "source2/server_spawngroup_mgr.h"
#include "source2/client_fake_spawn_group.h"

// src: guess - returns true when the spawn group is absent or its CSpawnGroupDesc::m_nFlags70 is zero
bool IsSpawnGroupUnflagged(SpawnGroupHandle_t hSpawnGroup) {
    SpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry) {
        uint32_t nFlags;
        {
            CSpawnGroupDesc desc;
            pEntry->m_pSpawnGroup->CopySpawnGroupDesc(&desc);
            nFlags = desc.m_nFlags70;
        }
        if (nFlags != 0) {
            return false;
        }
    }
    return true;
}
