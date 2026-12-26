// src: "%d", "/", imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xbed1b0, 0xb3c810, 0xba38e0, 0xbfeed0 &
//                       client.dll:0xc06960, 0xa6e100, 0xaf2990, 0xc22c10.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/tier1_kv_pool_p26.h"

// 1. CUtlBlockPool::ResetBlocks (server:0xbed1b0 / client:0xc06960, 5ch 118 B x2, exact-refs)
void CUtlBlockPool::ResetBlocks() {
    CUtlBlockHeader* pKeep = nullptr;
    CUtlBlockHeader* pCur = m_pHead;
    while (pCur) {
        CUtlBlockHeader* pNext = pCur->m_pNext;
        if (pCur->m_nBlockIndex > 0) {
            g_pMemAlloc->Free(pCur);
        } else {
            pKeep = pCur;
            pCur->m_pNext = nullptr;
        }
        pCur = pNext;
    }
    m_pHead = pKeep;
    if (pKeep) {
        pKeep->m_nFreeBytes = pKeep->m_nTotalBytes - kBlockHeaderBytes;
    }
}

// 2. DestroyOwnedBlockVector (server:0xb3c810 / client:0xa6e100, 7ch 202 B x2, exact-refs)
void DestroyOwnedBlockVector(CUtlOwnedBlockVector* pVec) {
    delete pVec;
}

// 3. SetBodygroupBits (server:0xba38e0 / client:0xaf2990, 3ch 138 B x2)
void SetBodygroupBits(const CBodyGroupTable* pTable, uint64_t* pBodyMask, int32_t nGroup, int32_t nValue) {
    if (!pTable) {
        return;
    }
    if (nGroup >= pTable->GetNumBodyGroups()) {
        return;
    }
    if (nValue >= pTable->GetNumBodyGroupModels(nGroup)) {
        nValue = 0;
    }
    uint64_t nMask = pTable->GetBodyGroupMask(nGroup);
    uint64_t nBits = pTable->GetBodyGroupBits(nGroup, nValue);
    *pBodyMask = (*pBodyMask & ~nMask) | nBits;
}

// 5. CInlineInt16List::FormatPath (server:0xbfeed0 / client:0xc22c10, 3ch 163 B x2)
CUtlStringPathOut CInlineInt16List::FormatPath() const {
    CUtlStringPathOut sResult;
    int32_t nCount = m_nCount;
    if (nCount > 0) {
        const int16_t* pCur = m_bUsingHeap ? m_pHeap : m_aInline;
        for (int32_t i = 0; i < nCount; ++i, ++pCur) {
            sResult.Append(CFmtStrN256("%d", *pCur).Access());
            if (i != nCount - 1) {
                sResult.Append("/");
            }
        }
    }
    return sResult;
}
