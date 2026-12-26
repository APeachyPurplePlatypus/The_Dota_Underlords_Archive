// Link-time (/GL) group: client.dll:0x874dd0 CPhysObjSaveRestoreOps::Restore (181 B), its only callee 0x874a10
// CPhysSaveRestoreBlockHandler::QueueRestore (441 B, 3 chunks) and 0x883d90, the Insert of the map of queued restores (378 B).
// The link drops the handler argument (one global object) and the insertion mode (always 0).
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_entity_index_lookup.h"
#include "source2/client_entity_handle_lookup.h"
#include "include/phys_queue_restore.h"

// The entity-system form of a handle, as server_entity_iteration.h has it for the server
inline CEntityHandle EntitySystemHandle(CEntityHandle hEntity) {
    return CEntityHandle(EntityHandleEntryIndex(hEntity) | (static_cast<int>(hEntity.GetSerialNumber()) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS));
}

inline CEntityIdentity* EntitySystemIdentity(const CEntityHandle& hEntity) { // guess: name
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = reinterpret_cast<const CConcreteEntityListView*>(&g_pClientEntitySystem->m_EntityList)->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

// public SDK CEntitySystem::GetEntityInstance( CEntityHandle ), the handle by value
inline C_BaseEntity* EntitySystemInstance(CEntityHandle hEntity) { // guess: name
    CEntityIdentity* pIdentity = EntitySystemIdentity(hEntity);
    return pIdentity ? reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance) : nullptr;
}

// client.dll:0x874dd0
void CPhysObjSaveRestoreOps::Restore(const PhysObjSaveRestoreDetail::SaveRestoreFieldInfo_Phys& fieldInfo,
                                     PhysObjSaveRestoreDetail::IRestorePhys* pRestore) {
    C_BaseEntity* pOwnerEntity = pRestore->GetGameSaveRestoreInfo()->m_pCurrentEntityContext;
    if (!pOwnerEntity) // as in the SDK: the handle is asked of the entity that is not there
        pOwnerEntity = EntitySystemInstance(EntitySystemHandle(pOwnerEntity->GetEntityHandle()));
    if (m_nPhysObjType == 0)
        return;
    g_PhysSaveRestoreBlockHandler.QueueRestore(pOwnerEntity, fieldInfo.pTypeDesc, static_cast<void**>(fieldInfo.pField), m_nPhysObjType);
}

// client.dll:0x10beec0; destroyed by 0xc80be0
CPhysSaveRestoreBlockHandler g_PhysSaveRestoreBlockHandler;
