// server.dll:0x728810 / client.dll:0x6ecf70 (382 B): releases the token table and then the save data itself; the last user
// of the shared save memory deletes it. src: str "CSaveMemory"; public Source SDK saverestore (SaveFree of both blocks)
#include "source2/entity2saverestore.h"

void CEntity2SaveRestore::FreeSaveData(CSaveRestoreData* pData) {
    char** pTokens = pData->m_pTokens;
    pData->m_nTokenCount = 0;
    pData->m_pTokens = nullptr;
    if (pTokens)
        m_SaveMem.Release();
    pData->~CSaveRestoreData();
    m_SaveMem.Release();
}
