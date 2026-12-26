#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlblockmemory.h` (Source 2 tier1 CUtlBlockMemory<T, I>)
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/tier1/utlmemory.h"

template <class T, class I>
class CUtlBlockMemory {
public:
    void ChangeSize(int nBlocks);

    int BlockSize() const { return m_nIndexMask + 1; }

    T** m_pMemory;      // +0x00
    int m_nBlocks;      // +0x08
    uint32_t m_nIndexMask : 27; // +0x0c  src: client.dll:0xbc6020 (CParticleCallbackBlockMemory, same layout)
    uint32_t m_nIndexShift : 5;
};

template <class T, class I>
void CUtlBlockMemory<T, I>::ChangeSize(int nBlocks) {
    int nBlocksOld = m_nBlocks;
    m_nBlocks = nBlocks;

    // free the blocks that fall off the end
    for (int i = nBlocks; i < nBlocksOld; ++i) {
        g_pMemAlloc->Free(m_pMemory[i]);
    }

    if (m_pMemory) {
        m_pMemory = (T**)g_pMemAlloc->Realloc(m_pMemory, m_nBlocks * sizeof(T*));
    } else {
        m_pMemory = (T**)g_pMemAlloc->Alloc(m_nBlocks * sizeof(T*));
    }

    if (!m_pMemory) {
        UTL_ERROR(TIER1_PATH "utlblockmemory.h", 0x119, __FUNCTION__,
                  "CUtlBlockMemory overflow!\n");
    }

    // allocate the new blocks
    int nBlockSize = BlockSize();
    for (int i = nBlocksOld; i < m_nBlocks; ++i) {
        m_pMemory[i] = (T*)g_pMemAlloc->Alloc(nBlockSize * sizeof(T));
    }
}
