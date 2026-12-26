// src: RTTI .?AVCSaveRestoreFileData@@ (vtable client.dll:0xe52318, slots 1 and 3).
#include "source2/tier0_memalloc.h"
#include "source2/saverestore_file_data.h"
#include "source2/tier1/utlbuffer.h"

// client.dll:0x6ec3a0 / server.dll:0x7277f0 (211 B)
bool CSaveRestoreFileData::ReadFile(const char* pszName, CUtlBuffer& buffer) {
    buffer.Clear();
    int nIndex = m_Files.Find(pszName);
    if (nIndex == m_Files.InvalidIndex()) {
        return false;
    }
    const CUtlVector<unsigned char>* pData = m_Files.m_Elements.Element(nIndex);
    buffer.Put(pData->Base(), pData->Count());
    return true;
}

// client.dll:0x6ec480 / server.dll:0x7278d0 (9 B)
void CSaveRestoreFileData::RemoveAllFiles() {
    m_Files.RemoveAll();
}
