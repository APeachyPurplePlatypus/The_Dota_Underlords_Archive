// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (IGameSpawnGroupMgr slot 5, client.dll:0x2c8ab0);
//      str "%s:  SpawnGroupSpawnEntities\n" (client.dll:0xd7e030).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_spawngroup_mgr.h"

extern int g_LogChannelSpawnGroup; // src: client.dll:0x114cabc; guess: name

static inline bool IsClientOnlySpawnGroup(SpawnGroupHandle_t hSpawnGroup) { // guess: name
    return hSpawnGroup >= 0x80000000u && hSpawnGroup != 0xffffffffu;
}

// client.dll:0x2c8ab0 (623 B, 3 chunks)
void CSpawnGroupMgrGameSystem::SpawnGroupSpawnEntities(SpawnGroupHandle_t hSpawnGroup) {
    ClientSpawnGroupEntry_t* pEntry = FindSpawnGroup(hSpawnGroup);

    LoggingSystem_IsChannelEnabled(g_LogChannelSpawnGroup, LS_MESSAGE)
        ? LoggingSystem_Log(g_LogChannelSpawnGroup, LS_MESSAGE, "%s:  SpawnGroupSpawnEntities\n",
                            pEntry->GetDescription().Get())
        : 0;

    if (IsClientOnlySpawnGroup(hSpawnGroup)) {
        SpawnGroupSpawnEntitiesInternal(hSpawnGroup);
        return;
    }

    pEntry->m_pSpawnGroup->SetEntitiesSpawned(true);

    int nInsertAt = m_vecQueueA.Count();
    for (int i = 0; i < m_vecQueueA.Count(); ++i) {
        if (m_vecQueueA[i] > hSpawnGroup) {
            nInsertAt = i;
            break;
        }
    }
    m_vecQueueA.InsertBefore(nInsertAt, hSpawnGroup);
}
