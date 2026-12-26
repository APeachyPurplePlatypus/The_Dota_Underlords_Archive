// src: CKV3StringPool::FindStringIndex (server.dll:0x76fdf0 / client.dll:0x724690, 1ch 295 B x2 = 2 rows).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "include/kv3_stringpool_lookup.h"

int CKV3StringPoolLookup::FindStringIndex(const char* pszStr, int nLen) const {
    uint32_t nHash = MurmurHash2Bytes(pszStr, nLen, 0x31415926u);
    int nSlot = DoFindSlot(pszStr, nHash);
    if (nSlot == -1)
        return -1;
    return m_HashTable.m_Memory.m_pMemory[nSlot].m_nIndex;
}
