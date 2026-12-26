// src: RTTI (.?AVCEntitySaveRestoreBlockHandler@@ in client.dll & server.dll)
//      str "%s | " @ 0xe4be24, "ETABLE" @ 0xe4be1c
// Reconstructed Source 2 CEntitySaveRestoreBlockHandler methods (2-DLL: 4 RVAs / +1,510 B):
//   WriteSaveHeaders (client:0x6f4ca0 / server:0x7330d0, 378 B x2),
//   ReadRestoreHeaders (client:0x6f4e20 / server:0x733250, 377 B x2).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/entity_saverestore_handler.h"

// client.dll:0x6f4ca0 / server.dll:0x7330d0 (378 B x2)
void CEntitySaveRestoreBlockHandler::WriteSaveHeaders(IESRSave* pSave) {
    CESRSaveScope scope(pSave, CESRFmtStr("%s | ", GetBlockName()).Access());
    CESRSaveRestoreData* pSaveData = pSave->GetGameSaveRestoreInfo();
    int32_t nCount = pSaveData->m_nEntityCount;
    pSave->WriteInt(&nCount, 1);
    for (int32_t i = 0; i < nCount; ++i) {
        pSave->WriteFields("ETABLE", &pSaveData->m_pTable[i], nullptr, g_ESREntityTableMap.m_pFields, g_ESREntityTableMap.m_nNumFields);
    }
}

// client.dll:0x6f4e20 / server.dll:0x733250 (377 B x2)
void CEntitySaveRestoreBlockHandler::ReadRestoreHeaders(IESRRestore* pRestore) {
    CESRRestoreScope scope(pRestore, CESRFmtStr("%s | ", GetBlockName()).Access());
    CESRSaveRestoreData* pSaveData = pRestore->GetGameSaveRestoreInfo();
    int32_t nCount;
    pRestore->ReadInt(&nCount, 1, 0);
    pSaveData->InitEntities(nCount);
    for (int32_t i = 0; i < pSaveData->m_nEntityCount; ++i) {
        pRestore->ReadFields("ETABLE", &pSaveData->m_pTable[i], nullptr, g_ESREntityTableMap.m_pFields, g_ESREntityTableMap.m_nNumFields);
    }
}
