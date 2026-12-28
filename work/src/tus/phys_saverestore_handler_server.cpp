// src: RTTI .?AVCPhysSaveRestoreBlockHandler@@ slots 3, 4 and 6; public Source SDK physics_saverestore.cpp.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/phys_saverestore_handler.h"
#include "source2/physics_game_system.h"
#include "source2/server_world_gamesystem.h" // g_pWorldEntitySystem

// server.dll:0x8c9440
void CPhysSaveRestoreBlockHandler::WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) {
    pSave->WriteShort(&g_nPhysSaveVersion);
    pSave->WriteAll(&m_SaveHeader, &g_PhysSaveHeaderDataMap);
}

// server.dll:0x8c9490
void CPhysSaveRestoreBlockHandler::PostSave() {
    m_QueuedSaves.m_heap.Purge();
}

// server.dll:0x8c9500
void CPhysSaveRestoreBlockHandler::ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) {
    m_fDoLoad = (pRestore->ReadShort() == g_nPhysSaveVersion);
    pRestore->ReadAll(&m_SaveHeader, &g_PhysSaveHeaderDataMap);
}

// public SDK CGameEntitySystem::RemoveListenerEntity, expanded in PostRestore. gameentitysystem.h describes the vector with a class
// of its own (same layout), therefore the conversion.
static void RemoveListenerEntity(CGameEntitySystem* pEntitySystem, IEntityListener* pListener) {
    reinterpret_cast<CUtlVector<IEntityListener*>&>(pEntitySystem->m_Listeners).FindAndRemove(pListener);
}

// server.dll:0x8c9b70 (721 B)
void CPhysSaveRestoreBlockHandler::PostRestore() {
    IPhysicsSpawnGroupWorld* pWorld = g_pPhysicsGameSystem->GetWorld(WorldGroupId_t(), 0)->m_pWorld;
    if (pWorld)
        pWorld->PostRestore();

    unsigned short i = m_QueuedRestores.FirstInorder();
    while (i != m_QueuedRestores.InvalidIndex()) {
        delete m_QueuedRestores[i];
        i = m_QueuedRestores.NextInorder(i);
    }

    m_QueuedRestores.RemoveAll();

    RemoveListenerEntity(g_pWorldEntitySystem, this);
}

// server.dll:0x8ca1f0 (377 B)
void CPhysSaveRestoreBlockHandler::OnEntityDeleted(CEntityInstance* pEntity) {
    if (!pEntity)
        return;

    unsigned short iQueue = m_QueuedRestores.FindKey(reinterpret_cast<CSharedBaseEntity*>(pEntity));
    if (iQueue != m_QueuedRestores.InvalidIndex()) {
        delete m_QueuedRestores[iQueue];
        m_QueuedRestores.RemoveAt(iQueue);
    }
}
