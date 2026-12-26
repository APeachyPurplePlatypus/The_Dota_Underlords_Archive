// src: RTTI .?AVCPhysSaveRestoreBlockHandler@@ slots 3, 4 and 6; public Source SDK physics_saverestore.cpp.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/phys_saverestore_handler.h"

// client.dll:0x873f30
void CPhysSaveRestoreBlockHandler::WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) {
    pSave->WriteShort(&g_nPhysSaveVersion);
    pSave->WriteAll(&m_SaveHeader, &g_PhysSaveHeaderDataMap);
}

// client.dll:0x873f80
void CPhysSaveRestoreBlockHandler::PostSave() {
    m_QueuedSaves.m_heap.Purge();
}

// client.dll:0x873fd0
void CPhysSaveRestoreBlockHandler::ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) {
    m_fDoLoad = (pRestore->ReadShort() == g_nPhysSaveVersion);
    pRestore->ReadAll(&m_SaveHeader, &g_PhysSaveHeaderDataMap);
}
