// src: public/tier1/memblockallocator.h, tier1/memblockallocator.cpp
//      server.dll:0xbed380..0xbed55c, client.dll:0xc06b30..0xc06d0c (CUtlMemoryBlockAllocator::Alloc, 476 B x2/3, 3 chunks)
// Reconstructed Source 2 Translation Unit: tier1/memblockallocator.cpp.
// Recipe: tier1 area, 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "../../include/source2/tier0/basetypes.h"
#include "../../include/source2/tier1/memblockallocator.h"

MemBlockHandle_t CUtlMemoryBlockAllocator::Alloc(uint32_t nSize) { // src: server.dll:0xbed380, client.dll:0xc06b30
    int iPage = -1;
    if (m_MemPages.Count() > 1 && m_MemPages.Tail().m_nTotalSize - m_MemPages.Tail().m_nUsedSize > nSize) {
        iPage = m_MemPages.Count() - 1;
    } else {
        for (int i = 0; i < m_MemPages.Count(); ++i) {
            if (m_MemPages[i].m_nTotalSize - m_MemPages[i].m_nUsedSize >= nSize) {
                iPage = i;
                break;
            }
        }
    }

    if (iPage == -1) {
        if (static_cast<uint32_t>(m_MemPages.Count()) >= (1u << m_nMaxPagesExp)) {
            return 0xFFFFFFFFu;
        }

        iPage = m_MemPages.AddToTail();
        uint32_t nAllocSize = 0x800u;
        if (iPage >= 8) {
            nAllocSize = (iPage < 16) ? 0x10000u : 0x80000u;
        }
        nAllocSize = Max<uint32_t>(nAllocSize, m_nPageSize);
        nAllocSize = Max<uint32_t>(nSize, nAllocSize);

        m_MemPages[iPage].m_pMemory = static_cast<uint8_t*>(g_pMemAlloc->Alloc(nAllocSize));
        m_MemPages[iPage].m_nTotalSize = nAllocSize;
        m_MemPages[iPage].m_nUsedSize = 0;
    }

    MemPage_t& page = m_MemPages[iPage];
    uint32_t nOffset = page.m_nUsedSize;
    page.m_nUsedSize += nSize;
    return ((iPage & m_nPageIndexMask) << m_nPageIndexShift) | (nOffset & m_nBlockOffsetMask);
}
