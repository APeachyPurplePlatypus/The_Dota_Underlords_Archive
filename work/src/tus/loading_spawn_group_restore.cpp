// server.dll:0x742cb0 (449 B): the entities of a loading spawn group are restored from a save, the ones left over are destroyed
// src: RTTI .?AVCLoadingSpawnGroup@@ slot 11; str "SV:  CLoadingSpawnGroup::RestoreEntities destroying ignored precached
//      entity:  %d %s [%s]\n". guess: parameter names, they are only handed on
#include "source2/server_engine_dac_concommands.h"
#undef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the sized operator delete (server.dll:0xb7f090)
#include "source2/entity_handle_parts.h"
#include "source2/gameentitysystem.h"
#include "source2/loading_spawn_group.h"
#include "source2/saverestore_blockset.h"

extern CGameEntitySystem* g_pWorldEntitySystem;          // src: server.dll:0x12b3880
extern CSaveRestoreBlockSet g_GameSaveRestoreBlockSet;   // src: server.dll:0x11f69d0, str "g_pGameSaveRestoreBlockSet" (0x84a722)
extern int LOG_SAVE_RESTORE;                             // src: server.dll:0x1289198

// public Source 2 SDK CEntityIdentity::GetRefEHandle
inline CEntityHandle IdentityRefEHandle(const CEntityIdentity* pIdentity) { // guess: name
    int nSerial = static_cast<int>(pIdentity->m_EHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int>(pIdentity->m_flags & 1u);
    return CEntityHandle((static_cast<uint32_t>(nSerial) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) |
                         EntityHandleEntryIndex(CEntityHandle(pIdentity->m_EHandle)));
}

void CLoadingSpawnGroup::RestoreEntities(int nArg, void* pSource, void* pContext, void* pInfo, void* pResult) {
    static_cast<ServerEngineCmdDetail::IEntity2SaveRestore*>(g_pWorldEntitySystem->m_pListenerAux)
        ->RestoreSpawnGroupEntities(&g_GameSaveRestoreBlockSet, pSource, this, nArg, pInfo, pContext, pResult);

    for (int i = 0; i < m_vecEntities.Count(); i++) {
        const_cast<CEntityKeyValues*>(m_vecEntities[i].m_pKeyValues)->Release(); // the spawn information of the SDK holds it const
        CEntityIdentity* pEntity = m_vecEntities[i].m_pEntity;
        if (!pEntity)
            continue;
        if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_SAVE_RESTORE, LS_MESSAGE,
                              "SV:  CLoadingSpawnGroup::RestoreEntities destroying ignored precached entity:  %d %s [%s]\n",
                              EntityHandleEntryIndex(IdentityRefEHandle(pEntity)), pEntity->GetClassname(), pEntity->m_name ? pEntity->m_name : "");
        }
        g_pWorldEntitySystem->QueueDestroyEntity(pEntity);
    }

    CGameEntitySystem* pEntitySystem = g_pWorldEntitySystem;
    m_vecEntities.RemoveAll();
    pEntitySystem->ExecuteQueuedDeletion();
}
