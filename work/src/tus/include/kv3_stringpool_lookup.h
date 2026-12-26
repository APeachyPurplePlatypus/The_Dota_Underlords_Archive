#pragma once
// src: CKV3StringPool::FindStringIndex (server.dll:0x76fdf0 / client.dll:0x724690, 1ch 295 B x2 = 2 rows);
//      inherits frozen CKV3StringPool from tier1/kv3.h read-only (zero added fields).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/kv3.h"

struct CKV3StringPoolLookup : public CKV3StringPool {
    int FindStringIndex(const char* pszStr, int nLen) const;

    int DoFindSlot(const char* pszStr, uint32_t nHash) const {
        if (m_HashTable.m_nCount == 0)
            return -1;
        const CKV3StringPoolEntry* pBuckets = m_HashTable.m_Memory.m_pMemory;
        uint32_t nMask = static_cast<uint32_t>(m_HashTable.m_Memory.m_nAllocationCount - 1);
        uint32_t nHome = nMask & nHash;
        int32_t nFirst = pBuckets[nHome].m_nFlagsAndHash;
        if (static_cast<uint32_t>((nFirst & static_cast<int32_t>(nMask)) | (nFirst >> 31)) != nHome)
            return -1;
        int nSlot = static_cast<int>(nHome);
        while (true) {
            const CKV3StringPoolEntry* pCur = &pBuckets[static_cast<uint32_t>(nSlot)];
            int32_t nFlags = pCur->m_nFlagsAndHash;
            if (static_cast<uint32_t>((nFlags & static_cast<int32_t>(nMask)) | (nFlags >> 31)) == nHome) {
                if (((nFlags ^ static_cast<int32_t>(nHash)) & 0x3FFFFFFF) == 0) {
                    const char* pCand = GetStringByIndex(pCur->m_nIndex);
                    if (strcmp(pszStr, pCand) == 0) {
                        return nSlot;
                    }
                }
                if ((nFlags & 0x40000000) != 0)
                    return -1;
            }
            nSlot = static_cast<int>((static_cast<uint32_t>(nSlot) + 1) & nMask);
        }
    }
};
static_assert(sizeof(CKV3StringPoolLookup) == sizeof(CKV3StringPool), "CKV3StringPoolLookup size");
