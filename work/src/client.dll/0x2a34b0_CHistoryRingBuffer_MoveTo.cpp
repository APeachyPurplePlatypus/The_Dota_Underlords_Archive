// src: guess - CHistoryRingBuffer move-assign helper (client.dll:0x2a34b0, 212 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier0_memalloc.h"

// src: guess - interpolation history ring buffer matching client.dll:0x255a90 / 0x2a34b0
struct CHistoryRingBuffer_2a34b0 {
    void* m_pData;               // +0x00
    uint32_t m_nHeadIdx : 6;     // +0x08 bits 0..5
    uint32_t m_nElemCount : 6;   // +0x08 bits 6..11
    uint32_t m_bTrivialCopy : 1; // +0x08 bit 12
    uint32_t m_nCount : 6;       // +0x08 bits 13..18
    uint32_t m_nCapacity : 6;    // +0x08 bits 19..24
    uint32_t m_nFlags : 6;       // +0x08 bits 25..30
    uint32_t m_nReserved : 1;    // +0x08 bit 31
    int32_t m_nLastHead;         // +0x0c

    void Clear() {
        m_nHeadIdx = 0;
        m_nCount = 0;
        m_nLastHead = -1;
    }

    void Purge() {
        m_nCapacity = 0;
        if (m_pData) {
            void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(7));
            g_pMemAlloc->RegionFree(0x37, pAligned[-1]);
        }
        m_pData = nullptr;
        Clear();
    }

    // src: guess - transfers buffer ownership into pDst and resets this (client.dll:0x2a34b0, 212 B)
    void MoveTo(CHistoryRingBuffer_2a34b0* pDst);
};
static_assert(sizeof(CHistoryRingBuffer_2a34b0) == 0x10, "CHistoryRingBuffer_2a34b0 size");

void CHistoryRingBuffer_2a34b0::MoveTo(CHistoryRingBuffer_2a34b0* pDst) {
    pDst->Purge();
    pDst->m_pData = m_pData;
    pDst->m_nHeadIdx = m_nHeadIdx;
    pDst->m_nElemCount = m_nElemCount;
    pDst->m_bTrivialCopy = m_bTrivialCopy;
    pDst->m_nCount = m_nCount;
    pDst->m_nCapacity = m_nCapacity;
    pDst->m_nFlags = m_nFlags;
    pDst->m_nLastHead = m_nLastHead;

    m_pData = nullptr;
    m_nHeadIdx = 0;
    m_nCount = 0;
    m_nCapacity = 0;
    m_nLastHead = -1;
}
