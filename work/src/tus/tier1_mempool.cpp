// src: src/tier1/mempool.cpp (server.dll:0xbece00, 0xbeda80, 0xbee110, 0xbee7b0; client.dll:0xc065b0, 0xc07270, 0xc07900, 0xc07d20)
// str: "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\mempool.cpp",
//      "CUtlMemoryPoolBase::CUtlMemoryPoolBase",
//      "CUtlMemoryPoolBase: Cannot specify 0 elements to grow each time!\n"
// Recipe: area tier1, toolset 14.29.30148, profile valve, /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <new>

#include "source2/tier0/basetypes.h"
#include "source2/tier0_fastmutex.h"
#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlrbtree.h"
#include "source2/tier1/utltshash.h"

#define MEMPOOL_CPP_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\mempool.cpp"

// src: public/tier0/memalloc.h MemAlloc_FreeAligned (server.dll:0xbee23b, 0xbee85d)
static inline void MemAlloc_FreeAligned(void* pMemBlock) {
    if (pMemBlock) {
        g_pMemAlloc->RegionFree(
            0x37, *reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pMemBlock) & ~7ULL) - 8)
        );
    }
}

// src: public/tier1/mempool.h CUtlMemoryPool::CBlob (server.dll:0xbed7b0..0xbed7c8, 0xbee9b0)
struct CMemPoolBlob { // guess: name
    CMemPoolBlob* volatile m_pNext; // volatile: lock-free blob queue next link at +0x00 (server.dll:0xbee9b0)
    int m_NumBytes;                 // +0x08
};
static_assert(sizeof(CMemPoolBlob) == 0x10, "CMemPoolBlob size");

// src: server.dll:0xbece86 (operator new(0x50)), 0xbeda9c (m_Mutex at +0x40), 0xbee195 (m_Tree at +0x10)
struct CMemPoolBlobRBTree { // guess: name
    CMemPoolBlobRBTree* m_pNext;   // +0x00
    int m_NumBytes;                // +0x08
    CUtlRBTree<void*, int> m_Tree; // +0x10..+0x40
    CThreadFastMutex m_Mutex;      // +0x40..+0x50
};
static_assert(sizeof(CMemPoolBlobRBTree) == 0x50, "CMemPoolBlobRBTree size");

// src: server.dll:0xbecef0 (stored into pBlob->m_Tree.m_LessFunc)
static bool MemPoolPtrLess(void* const& a, void* const& b) { // guess: name
    return a < b;
}

// src: server.dll:0xbece00, client.dll:0xc065b0 (484 B x 2)
CUtlMemoryPoolBase::CUtlMemoryPoolBase(int nBlockSize, int nBlocksPerBlob, int nAlignment, int nGrowMode, const char* pszAllocOwner) {
    (void)pszAllocOwner;
    if (g_pMemAlloc->IsStackStatsPoolsDisabled()) {
        nGrowMode = UTLMEMORYPOOL_GROW_RBTREE;
    }

    uint16_t nAlignArg = static_cast<uint16_t>(nAlignment);
    m_nAlignment = Max<uint16_t>(8, nAlignArg);
    size_t nSize = Max<size_t>(static_cast<size_t>(8), static_cast<size_t>(nBlockSize));
    m_BlocksPerBlob = nBlocksPerBlob;
    int nAlignInt = m_nAlignment;
    m_BlockSize = static_cast<int>((static_cast<int>(nSize) + nAlignInt - 1) & -nAlignInt);
    m_PeakAlloc = 0;
    m_GrowMode = nGrowMode;

    if (m_GrowMode == UTLMEMORYPOOL_GROW_RBTREE) {
        CMemPoolBlobRBTree* pBlob = new CMemPoolBlobRBTree;
        pBlob->m_NumBytes = 0;
        pBlob->m_pNext = nullptr;
        void** ppPrev = reinterpret_cast<void**>(_InterlockedExchangePointer(&m_Blobs.m_ppTail, pBlob));
        *ppPrev = pBlob;
        if (static_cast<uint32_t>(pBlob->m_Tree.m_NumElements) <= 1u) {
            pBlob->m_Tree.m_LessFunc = MemPoolPtrLess;
        }
    }

    if (m_BlocksPerBlob <= 0) {
        UTL_ERROR(
            MEMPOOL_CPP_PATH,
            0xa1,
            "CUtlMemoryPoolBase::CUtlMemoryPoolBase",
            "CUtlMemoryPoolBase: Cannot specify 0 elements to grow each time!\n"
        );
    }

    m_nNumBlobs = 0;
    m_BlocksAllocated = 0;
}

// src: server.dll:0xbeda80, client.dll:0xc07270 (402 B x 2)
void CUtlMemoryPoolBase::Clear() {
    if (m_GrowMode == UTLMEMORYPOOL_GROW_RBTREE) {
        CMemPoolBlobRBTree* pBlob = static_cast<CMemPoolBlobRBTree*>(m_Blobs.m_pHead);
        pBlob->m_Mutex.Lock(MEMPOOL_CPP_PATH, 0xfb);
        m_nNumBlobs = 0;
        m_BlocksAllocated = 0;
        ClearBlobs(pBlob, nullptr);
        pBlob->m_Mutex.Unlock();
        return;
    }

    void* pFree = nullptr;
    // volatile: atomic blob queue head exchanged during Clear (server.dll:0xbedb3c)
    void* volatile* ppBlobHead = &m_Blobs.m_pHead;
    void* pBlobs = m_Blobs.DetachHead(ppBlobHead);
    if (pBlobs) {
        pFree = m_FreeBlocks.DetachAll();
        m_nNumBlobs = 0;
        m_BlocksAllocated = 0;
        m_Blobs.DetachTail(ppBlobHead, pBlobs);
    }
    ClearBlobs(pBlobs, pFree);
}

// src: server.dll:0xbee110, client.dll:0xc07900 (431 B x 2)
void CUtlMemoryPoolBase::Free(void* pMem) {
    if (!pMem) {
        return;
    }
    if (m_GrowMode == UTLMEMORYPOOL_GROW_RBTREE) {
        CMemPoolBlobRBTree* pBlob = static_cast<CMemPoolBlobRBTree*>(m_Blobs.m_pHead);
        pBlob->m_Mutex.Lock(MEMPOOL_CPP_PATH, 0x283);
        int idx = pBlob->m_Tree.Find(pMem);
        if (idx != pBlob->m_Tree.InvalidIndex()) {
            --m_BlocksAllocated;
            pBlob->m_Tree.RemoveAt(idx);
            MemAlloc_FreeAligned(pMem);
        }
        pBlob->m_Mutex.Unlock();
        return;
    }

    --m_BlocksAllocated;
    *reinterpret_cast<void**>(pMem) = nullptr;
    void* pNode = pMem;
    void** ppPrev = reinterpret_cast<void**>(_InterlockedExchangePointer(&m_FreeBlocks.m_ppTail, pNode));
    *ppPrev = pNode;
}

// src: server.dll:0xbee7b0, client.dll:0xc07d20 (544 B x 2)
void CUtlMemoryPoolBase::ClearBlobs(void* pBlobs, void* pFree) {
    (void)pFree;
    if (m_GrowMode == UTLMEMORYPOOL_GROW_RBTREE) {
        CMemPoolBlobRBTree* pBlob = static_cast<CMemPoolBlobRBTree*>(pBlobs);
        pBlob->m_Mutex.Lock(MEMPOOL_CPP_PATH, 0x149);
        for (int i = pBlob->m_Tree.FirstInorder(); i != pBlob->m_Tree.InvalidIndex(); i = pBlob->m_Tree.NextInorder(i)) {
            MemAlloc_FreeAligned(pBlob->m_Tree[i]);
        }
        pBlob->m_Tree.RemoveAll();
        pBlob->m_Mutex.Unlock();
        return;
    }

    CMemPoolBlob* pBlob = static_cast<CMemPoolBlob*>(pBlobs);
    while (pBlob != nullptr) {
        CMemPoolBlob* pNext = pBlob->m_pNext;
        g_pMemAlloc->FreeDirect(pBlob);
        if (!pNext) {
            break;
        }
        pBlob = pNext;
    }
}
