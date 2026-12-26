// src: RTTI CSaveRestoreBlockSet (server.dll:0x735d00 / client.dll:0x6f6ab0 PostRestore, 5ch 129 B x2, exact-refs;
//      server.dll:0x735610 / client.dll:0x6f63c0 WriteSaveHeaders, 5ch 153 B x2, exact-refs).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "include/saverestore_blockset_ops.h"

void CSaveRestoreBlockSet::PostRestore() {
    for (int i = 0; i < m_Handlers.m_Size; ++i) {
        m_Handlers.m_Memory.m_pMemory[i]->PostRestore();
    }
    m_BlockHeaders.Purge();
}

void CSaveRestoreBlockSet::WriteSaveHeaders(void* pSave) {
    for (int i = 0; i < m_Handlers.m_Size; ++i) {
        m_Handlers.m_Memory.m_pMemory[i]->WriteSaveHeaders(pSave);
    }
    m_BlockHeaders.Purge();
}
