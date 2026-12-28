// src: host.dll:0x27e920 (CKV3StringPool::FindOrAddString, 668 B 4-chunk, 3-DLL shared)
// Source 2 Tier1 kv3lib string pool insertion.

#include "source2/tier1/kv3.h"

const char** CKV3StringPool::FindOrAddString(const char** pOut, const char* pszStr, int nLen) {
    if (!pszStr || nLen <= 0 || pszStr[0] == '\0') {
        *pOut = nullptr;
        return pOut;
    }

    const char* pszExisting;
    FindString(&pszExisting, pszStr, nLen);
    if (pszExisting) {
        *pOut = pszExisting;
        return pOut;
    }

    uint32_t nHandle = m_BlockMemory.AllocAndCopy(pszStr, static_cast<uint32_t>(nLen + 1));
    int nStrIdx = m_vecStringOffsets.AddToTail();
    m_vecStringOffsets[nStrIdx] = nHandle;

    const CKV3StringPool* pPool = reinterpret_cast<const CKV3StringPool*>(
        reinterpret_cast<const char*>(&m_HashTable.m_Hash) + m_HashTable.m_Hash.m_nOffset);
    const char* pszStored = pPool->GetStringByIndex(nStrIdx);
    uint32_t nStoredLen = static_cast<uint32_t>(strlen(pszStored));
    uint32_t nHash = MurmurHash2Bytes(pszStored, static_cast<int>(nStoredLen), 0x31415926u);

    int h = m_HashTable.DoLookup(nStrIdx, nHash, nullptr);
    if (h == -1) {
        h = m_HashTable.DoInsertUnchecked(nHash, true);
        m_HashTable.m_Memory.m_pMemory[h].m_nIndex = nStrIdx;
    }

    *pOut = m_BlockMemory.GetPtr(nHandle);
    return pOut;
}
