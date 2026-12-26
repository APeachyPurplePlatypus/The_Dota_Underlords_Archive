// src: public/tier1/kv3.h, public/tier1/utlhashtable.h
//      host.dll:0x280400, server.dll:0xb5dcd0, client.dll:0xaaa480
// Canonical recipe: tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include "source2/tier1/utlhashtable.h"

// Prefix layout of CKV3Table (public/tier1/kv3.h) using the real CUtlHashtable<uint32_t, int> hash table
// so DoLookup inlines identically without modifying frozen work/include/source2/tier1/kv3.h.
struct CKV3Table {
    int m_nClusterIndex;                      // +0x00
    CUtlHashtable<uint32_t, int>* m_pHashTable; // +0x08
    int m_nKeyCount;                          // +0x10 (m_vecKeyHashes.m_Size)
    uint32_t* m_pKeyHashes;                   // +0x18 (m_vecKeyHashes.m_Memory.m_pMemory)

    int FindMemberVal(const uint32_t* pKeyHash, int* pOutBucket) const;
};

// src: str/neighbor kv3.h CKV3Table::FindMemberVal (host.dll:0x280400, 323 B x3)
int CKV3Table::FindMemberVal(const uint32_t* pKeyHash, int* pOutBucket) const {
    if (m_pHashTable) {
        int nIdx = m_pHashTable->DoLookup(*pKeyHash, *pKeyHash);
        if (nIdx != -1)
            return m_pHashTable->m_table.m_pMemory[nIdx].m_KV.m_Data;
        return -1;
    }

    int nCount = m_nKeyCount;
    int nHint = *pOutBucket;
    if (static_cast<uint32_t>(nHint) < static_cast<uint32_t>(nCount) && *pKeyHash == m_pKeyHashes[nHint]) {
        *pOutBucket = nHint + 1;
        return nHint;
    }

    for (int i = 0; i < nCount; ++i) {
        if (*pKeyHash == m_pKeyHashes[i]) {
            *pOutBucket = i + 1;
            return i;
        }
    }

    return -1;
}
