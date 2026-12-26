// src: host.dll:0x280220 (CKV3StringPool::FindString; 3-DLL shared across host.dll, server.dll, client.dll)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_stringpool.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

const char** CKV3StringPool::FindString(const char** pOut, const char* pszStr, int nLen) const { // src: host.dll:0x280220 (359B x3)
    uint32_t nHash = MurmurHash2Bytes(pszStr, nLen, 0x31415926u);
    int nFound = -1;
    if (m_HashTable.m_nCount != 0) {
        int nAlloc = m_HashTable.m_Memory.m_nAllocationCount;
        CKV3StringPoolEntry* pEntries = m_HashTable.m_Memory.m_pMemory;
        uint32_t nMask = (uint32_t)(nAlloc - 1);
        uint32_t nBucket = nHash & nMask;
        int32_t nHeadFlags = pEntries[nBucket].m_nFlagsAndHash;
        if ((uint32_t)((nHeadFlags & (int32_t)nMask) | (nHeadFlags >> 31)) == nBucket) {
            uint32_t nIdx = nBucket;
            for (;;) {
                int32_t nFlags = pEntries[nIdx].m_nFlagsAndHash;
                if ((uint32_t)((nFlags & (int32_t)nMask) | (nFlags >> 31)) == nBucket) {
                    if (((nFlags ^ (int32_t)nHash) & 0x3fffffff) == 0) {
                        const char* pszCand = GetStringByIndex(pEntries[nIdx].m_nIndex);
                        if (strcmp(pszStr, pszCand) == 0) {
                            nFound = (int)nIdx;
                            break;
                        }
                    }
                    if ((nFlags & 0x40000000) != 0) {
                        break;
                    }
                }
                nIdx = (nIdx + 1) & nMask;
            }
        }
    }
    if (nFound != -1) {
        int nStrIdx = m_HashTable.m_Memory.m_pMemory[nFound].m_nIndex;
        if (nStrIdx >= 0) {
            *pOut = GetStringByIndex(nStrIdx);
            return pOut;
        }
    }
    *pOut = nullptr;
    return pOut;
}
