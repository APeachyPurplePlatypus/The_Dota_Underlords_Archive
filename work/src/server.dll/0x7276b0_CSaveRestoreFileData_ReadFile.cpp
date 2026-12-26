// src: RTTI (.?AVCSaveRestoreFileData@@ in server.dll / client.dll);
//      public Source 2 tier1/utldict.h (CUtlDict<CUtlVector<uint8_t>*, int>),
//      tier1/utlvector.h (Purge, SetCountNonDestructively, CopyArray);
//      server.dll:0x7276b0 (316 B) and client.dll:0x6ec260 (316 B) twin.

#include "source2/saverestore_file_data.h"

// src: server.dll:0x2da1d0 / client.dll twin (out-of-line CUtlVector<unsigned char>::GrowVector)
template <>
void CUtlVector<unsigned char>::GrowVector(int num);

// server.dll:0x7276b0 / client.dll:0x6ec260 (316 B)
bool CSaveRestoreFileData::ReadFile(const char* pszName, CUtlVector<unsigned char>& data) {
    data.Purge();
    int nIndex = m_Files.Find(pszName);
    if (nIndex == m_Files.InvalidIndex()) {
        return false;
    }
    const CUtlVector<unsigned char>* pSrc = m_Files.m_Elements.Element(nIndex);
    int nCount = pSrc->Count();
    const unsigned char* pBase = pSrc->Base();
    data.SetCountNonDestructively(nCount);
    if (pBase) {
        for (int i = 0; i < nCount; ++i) {
            data[i] = pBase[i];
        }
    }
    return true;
}
