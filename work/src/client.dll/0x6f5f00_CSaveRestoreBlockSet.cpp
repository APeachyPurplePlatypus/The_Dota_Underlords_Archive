// src: RTTI (.?AVCSaveRestoreBlockSet@@, .?AVISaveRestoreBlockSet@@, .?AVISaveRestoreBlockHandler@@ in client.dll & server.dll)
// Reconstructed Source 2 CSaveRestoreBlockSet method (2-DLL, 2 RVAs / +400 B):
//   RestoreBlock (client:0x6f6830 / server:0x735a80, 200 B x2).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/saverestore_blockset.h"

// client.dll:0x6f6830 / server.dll:0x735a80 (200 B x2)
void CSaveRestoreBlockSet::RestoreBlock(
    IBsBlockHandler* pHandler, int32_t nBasePos,
    IBsRestore* pRestore, int32_t nArg5, bool bCreatePlayers) {
    const char* pszName = pHandler->GetBlockName();
    for (int32_t i = 0; i < m_BlockHeaders.Count(); ++i) {
        const SaveBlockHeader_t* pHdr = &m_BlockHeaders[i];
        if (strcmp(pHdr->m_szName, pszName) == 0) {
            if (pHdr->m_nLocBody != -1) {
                pRestore->SetReadPos(nBasePos + pHdr->m_nLocBody);
                pHandler->Restore(pRestore, nArg5, bCreatePlayers);
            }
            break;
        }
    }
}
