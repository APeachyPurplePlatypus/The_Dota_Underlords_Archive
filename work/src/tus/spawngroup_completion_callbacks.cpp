// src: RTTI (.?AVCSpawnGroupCompletionCallbackGameSystem@@ in server.dll & client.dll);
//      server.dll:0x742190 / client.dll:0x701360 (401 B / 7ch x 2),
//      server.dll:0x742330 / client.dll:0x701500 (519 B / 7ch x 2);
//      str "kv 0x%p AddRef refcount == %d\n" (CEntityKeyValues::AddRef).

#include "source2/entity_handle_parts.h"
#include "source2/spawngroup_callback_g11.h"

// server.dll:0x742190, client.dll:0x701360 (401 B, 7ch)
uint32_t CSpawnGroupCompletionCallbackGameSystem::AddSpawnGroupCompletionCallback(
    SpawnGroupHandle_t hSpawnGroup,
    CEntityInstance* pOwner,
    const CUtlDelegate<void(SpawnGroupHandle_t, const CUtlVector<CEntityHandle>&)>& callback) {
    CSpawnGroupCompletionCallbackGameSystem* pSystem = g_pSpawnGroupCompletionCallbackGameSystem;
    int nGroupIndex = pSystem->FindOrAddGroup(hSpawnGroup);
    int nIndex = pSystem->m_Callbacks[nGroupIndex].m_vecGroupCallbacks.AddToTail();
    CSpawnGroupCompletionCallback& entry = pSystem->m_Callbacks[nGroupIndex].m_vecGroupCallbacks[nIndex];
    SetHandlePartsFromEntity(entry.m_hOwner, pOwner);
    entry.m_Callback = callback;
    entry.m_nCallbackId = pSystem->m_nNextCallbackId++;
    return entry.m_nCallbackId;
}

// server.dll:0x742330, client.dll:0x701500 (519 B, 7ch)
uint32_t CSpawnGroupCompletionCallbackGameSystem::AddSpawnGroupEntityCallback(
    SpawnGroupHandle_t hSpawnGroup,
    CBaseEntity* pEntity,
    CEntityKeyValues* pKeyValues,
    CEntityInstance* pOwner,
    const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& callback) {
    CSpawnGroupCompletionCallbackGameSystem* pSystem = g_pSpawnGroupCompletionCallbackGameSystem;
    int nGroupIndex = pSystem->FindOrAddGroup(hSpawnGroup);
    int nIndex = pSystem->m_Callbacks[nGroupIndex].m_vecEntityCallbacks.AddToTail();
    CSpawnGroupEntityCallback& entry = pSystem->m_Callbacks[nGroupIndex].m_vecEntityCallbacks[nIndex];
    entry.m_pEntity = pEntity;
    SetHandlePartsFromEntity(entry.m_hOwner, pOwner);
    entry.m_Callback = callback;
    entry.m_pKeyValues = pKeyValues;
    entry.m_nCallbackId = pSystem->m_nNextCallbackId++;
    if (pKeyValues) {
        pKeyValues->AddRef();
    }
    return entry.m_nCallbackId;
}
