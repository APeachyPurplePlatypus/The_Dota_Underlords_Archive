// server.dll:0x742bc0 (237 B): the entities of a loading spawn group are queued for their spawn and created
// src: RTTI .?AVCLoadingSpawnGroup@@ slot 10; str "kv 0x%p Release refcount == %d\n" (CEntityKeyValues::Release);
//      QueueSpawnEntity and ExecuteQueuedCreation are names of the public Source 2 SDK (CEntitySystem)
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the sized operator delete (server.dll:0xb7f090)
#include "source2/gameentitysystem.h"
#include "source2/loading_spawn_group.h"

extern CGameEntitySystem* g_pWorldEntitySystem; // src: server.dll:0x12b3880

void CLoadingSpawnGroup::SpawnEntities() {
    int nCount = m_vecEntities.Count();
    for (int i = 0; i < nCount; i++) {
        g_pWorldEntitySystem->QueueSpawnEntity(m_vecEntities[i].m_pEntity, m_vecEntities[i].m_pKeyValues);
        const_cast<CEntityKeyValues*>(m_vecEntities[i].m_pKeyValues)->Release(); // the spawn information of the SDK holds it const
    }

    CGameEntitySystem* pEntitySystem = g_pWorldEntitySystem;
    m_vecEntities.RemoveAll();
    pEntitySystem->ExecuteQueuedCreation();
}
