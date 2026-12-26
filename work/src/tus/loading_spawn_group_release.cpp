// server.dll:0x742e80 (408 B): a loading spawn group gives its entities back and deletes itself
// src: RTTI .?AVCLoadingSpawnGroup@@ slot 12; str "kv 0x%p Release refcount == %d\n" (CEntityKeyValues::Release)
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the sized operator delete (server.dll:0xb7f090)
#include "source2/gameentitysystem.h"
#include "source2/loading_spawn_group.h"

extern CGameEntitySystem* g_pWorldEntitySystem; // src: server.dll:0x12b3880

void CLoadingSpawnGroup::Release() {
    for (int i = 0; i < m_vecEntities.Count(); i++) {
        const_cast<CEntityKeyValues*>(m_vecEntities[i].m_pKeyValues)->Release(); // the spawn information of the SDK holds it const
        g_pWorldEntitySystem->QueueDestroyEntity(m_vecEntities[i].m_pEntity);
    }

    CGameEntitySystem* pEntitySystem = g_pWorldEntitySystem;
    m_vecEntities.RemoveAll();
    pEntitySystem->ExecuteQueuedDeletion();
    delete this;
}
