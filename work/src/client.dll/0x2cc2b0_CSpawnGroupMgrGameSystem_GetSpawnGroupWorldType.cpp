// src: called by CRenderGameSystem for each created and destroyed spawn group (client.dll:0x2c2250, 0x2c2460), next to
//      GetWorldGroupId (client.dll:0x2caba0), whose lookup of the group it shares.
#include "source2/client_spawngroup_mgr.h"

int CSpawnGroupMgrGameSystem::GetSpawnGroupWorldType(SpawnGroupHandle_t hSpawnGroup) {
    ClientSpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry && pEntry->m_pSpawnGroup)
        return pEntry->m_pSpawnGroup->VFunc_8();
    return 0;
}
