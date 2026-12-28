#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlblockmemory.h` (Source 2 tier1 CUtlBlockMemory<T, I>)
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/tier1/utlmemory.h"

template <class T, class I>
class CUtlBlockMemory {
public:
    void ChangeSize(int nBlocks);
    // src: public Source 2 SDK tier1/utlblockmemory.h (hl2sdk, branches cs2 and dota), as it stands there: the temporaries are read from
    // `mem`, so `mem` keeps its own mask and shift. The two are bit-fields and cannot go through V_swap.
    void Swap(CUtlBlockMemory& mem) {
        V_swap(m_pMemory, mem.m_pMemory);
        V_swap(m_nBlocks, mem.m_nBlocks);
        {
            int temp = mem.m_nIndexMask;
            m_nIndexMask = mem.m_nIndexMask;
            mem.m_nIndexMask = temp;
        }
        {
            int temp = mem.m_nIndexShift;
            m_nIndexShift = mem.m_nIndexShift;
            mem.m_nIndexShift = temp;
        }
    }

    int BlockSize() const { return m_nIndexMask + 1; }
    int NumAllocated() const { return m_nBlocks * BlockSize(); }
    void Grow(int num = 1) { ChangeSize(m_nBlocks + num); }
    T& operator[](I i) { return m_pMemory[i >> m_nIndexShift][i & static_cast<int>(m_nIndexMask)]; }
    const T& operator[](I i) const { return m_pMemory[i >> m_nIndexShift][i & static_cast<int>(m_nIndexMask)]; }
    void Purge() {}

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
