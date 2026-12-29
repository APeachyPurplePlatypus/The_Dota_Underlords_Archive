// src: RTTI (.?AVCSaveRestoreBlockSet@@, vtable server.dll:0xef3b90 slot 1, 0x734ee0, 186 B;
//      public Source SDK game/shared/saverestore.cpp CSaveRestoreBlockSet::PreSave).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "../tus/include/saverestore_blockset_ops.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);

// src: public Source SDK tier1/strtools.h (V_strncpy inline wrapper around _V_strncpy)
static inline void V_strncpy(char* pDest, const char* pSrc, int nMaxLen) {
    _V_strncpy(pDest, pSrc, nMaxLen);
}

void CSaveRestoreBlockSet::PreSave(void* pSave, void* pData) {
    m_BlockHeaders.SetCountNonDestructively(m_Handlers.Count());
    for (int i = 0; i < m_Handlers.Count(); i++) {
        SaveRestoreBlockHeader_t* pHeader = &m_BlockHeaders[i];
        ISaveRestoreBlockHandler* pHandler = m_Handlers[i];
        V_strncpy(pHeader->m_sBlockName, pHandler->GetBlockName(), sizeof(pHeader->m_sBlockName));
        pHandler->PreSave(pSave, pData);
    }
}
