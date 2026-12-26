// src: RTTI .?AVCSpawnGroupMgrGameSystem@@; the object client.dll:0x1184170 and its map as in ReleaseSpawnGroup (0x2c81c0)
#include "source2/client_spawngroup_mgr.h"

// client.dll:0x2caba0 (328 B)
WorldGroupId_t CSpawnGroupMgrGameSystem::GetWorldGroupId(SpawnGroupHandle_t hSpawnGroup) {
    ClientSpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry) {
        CSpawnGroupDesc desc;
        pEntry->m_pSpawnGroup->CopySpawnGroupDesc(&desc);
        return desc.m_nFlags70;
    }
    return 0;
}
