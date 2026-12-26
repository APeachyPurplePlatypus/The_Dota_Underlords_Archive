// Link-time (/GL) group: server.dll:0x8ca490 CPhysObjSaveRestoreOps::Restore (69 B), its only callee 0x8ca030
// CPhysSaveRestoreBlockHandler::QueueRestore (441 B, 3 chunks) and 0x8cb1b0, the Insert of the map of queued restores (378 B).
// The link drops the handler argument (one global object) and the insertion mode (always 0).
#include "source2/server_entities.h"
#include "include/phys_queue_restore.h"

// server.dll:0x8ca490
void CPhysObjSaveRestoreOps::Restore(const PhysObjSaveRestoreDetail::SaveRestoreFieldInfo_Phys& fieldInfo,
                                     PhysObjSaveRestoreDetail::IRestorePhys* pRestore) {
    CBaseEntity* pOwnerEntity = pRestore->GetGameSaveRestoreInfo()->m_pCurrentEntityContext;
    if (m_nPhysObjType == 0)
        return;
    g_PhysSaveRestoreBlockHandler.QueueRestore(pOwnerEntity, fieldInfo.pTypeDesc, static_cast<void**>(fieldInfo.pField), m_nPhysObjType);
}

// server.dll:0x11f98b0; destroyed by 0xc446a0
CPhysSaveRestoreBlockHandler g_PhysSaveRestoreBlockHandler;
