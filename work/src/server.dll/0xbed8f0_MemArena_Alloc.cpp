// src: guess - Linear block arena allocator (server.dll:0xbed8f0 / client.dll:0xc070a0)
//   270 B x 2 = 540 B
#include <stddef.h>
#include <stdint.h>
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier1/utlvector.h"

struct MemArenaBlock {
    MemArenaBlock* m_pNext; // +0x00
    int m_nFreeBytes;       // +0x08
    int m_nCapacity;        // +0x0c
    int m_nTotalSize;       // +0x10
    uint32_t m_reserved[3]; // +0x14..+0x1f
};
static_assert(sizeof(MemArenaBlock) == 0x20, "MemArenaBlock size");

struct MemArena {
    MemArenaBlock* m_pHead; // +0x00
    int m_nBlockSize;       // +0x08
    bool m_bSearchAll;      // +0x0c

    void* Alloc(int nSize, int nAlign);
};

void* MemArena::Alloc(int nSize, int nAlign)
{
    if (nSize == 0) {
        return nullptr;
    }

    for (MemArenaBlock* pBlock = m_pHead; pBlock != nullptr; pBlock = pBlock->m_pNext) {
        int nAligned = pBlock->m_nFreeBytes & (-nAlign);
        if (nAligned >= nSize) {
            pBlock->m_nFreeBytes = nAligned - nSize;
            return reinterpret_cast<uint8_t*>(pBlock + 1) + (pBlock->m_nCapacity - nAligned - static_cast<int>(sizeof(MemArenaBlock)));
        }
        if (!m_bSearchAll) {
            break;
        }
    }

    MemArenaBlock* pNew;
    if (nSize <= (m_nBlockSize >> 1)) {
        pNew = static_cast<MemArenaBlock*>(g_pMemAlloc->Alloc(m_nBlockSize));
        pNew->m_nTotalSize = m_nBlockSize;
        pNew->m_pNext = m_pHead;
        pNew->m_nCapacity = m_nBlockSize;
        m_pHead = pNew;
        pNew->m_nFreeBytes = pNew->m_nCapacity - nSize - static_cast<int>(sizeof(MemArenaBlock));
    } else {
        size_t nAllocSize = (static_cast<size_t>(nSize) + 0x2fu) & ~static_cast<size_t>(0xfu);
        pNew = static_cast<MemArenaBlock*>(g_pMemAlloc->Alloc(nAllocSize));
        pNew->m_nTotalSize = static_cast<int>(nAllocSize);
        pNew->m_nCapacity = static_cast<int>(nAllocSize);
        pNew->m_nFreeBytes = 0;
        if (m_pHead) {
            pNew->m_pNext = m_pHead->m_pNext;
            m_pHead->m_pNext = pNew;
        } else {
            pNew->m_pNext = nullptr;
            m_pHead = pNew;
        }
    }
    return pNew + 1;
}
