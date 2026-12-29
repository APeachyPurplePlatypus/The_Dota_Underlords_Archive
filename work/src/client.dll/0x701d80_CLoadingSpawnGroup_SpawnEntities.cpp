// client.dll:0x701d80 (276 B): the entities of a loading spawn group are queued for their spawn and created
// (client counterpart of work/src/tus/loading_spawn_group_spawn.cpp server.dll:0x742bc0; client destroys
// client-only-flagged entities that are not in a client-only spawn group before queueing creation).
// src: RTTI .?AVCLoadingSpawnGroup@@ slot 10; str "kv 0x%p Release refcount == %d\n" (CEntityKeyValues::Release);
//      QueueDestroyEntity, QueueSpawnEntity and ExecuteQueuedCreation are names of the public Source 2 SDK (CEntitySystem).
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the sized operator delete (client.dll:0xacbeb0)
#include "source2/entity_class_init.h"
#include "source2/gameentitysystem.h"
#include "source2/loading_spawn_group.h"
#include "source2/spawngroup_handle.h"

extern CGameEntitySystem* g_pClientEntitySystem; // src: client.dll:0x118d6b0

static constexpr int32_t FENTCLASS_CLIENT_ONLY_SPAWN = 0x80; // guess: name; CEntityClass::m_nFlags bit 7 checked in client.dll:0x701dbc

// client.dll:0x701d80 (276 B, chained, slot 10)
void CLoadingSpawnGroup::SpawnEntities() {
    int nCount = m_vecEntities.Count();
    for (int i = 0; i < nCount; i++) {
        CEntityIdentity* pEntity = m_vecEntities[i].m_pEntity;
        CEntityClass* pClass = static_cast<CEntityClass*>(pEntity->m_pClass);
        if ((pClass->m_nFlags & FENTCLASS_CLIENT_ONLY_SPAWN) &&
            !IsClientOnlySpawnGroup(pEntity->m_nFlagsHigh)) {
            g_pClientEntitySystem->QueueDestroyEntity(pEntity);
        } else {
            g_pClientEntitySystem->QueueSpawnEntity(pEntity, m_vecEntities[i].m_pKeyValues);
        }
        const_cast<CEntityKeyValues*>(m_vecEntities[i].m_pKeyValues)->Release();
    }

    CGameEntitySystem* pEntitySystem = g_pClientEntitySystem;
    m_vecEntities.RemoveAll();
    pEntitySystem->ExecuteQueuedCreation();
}
