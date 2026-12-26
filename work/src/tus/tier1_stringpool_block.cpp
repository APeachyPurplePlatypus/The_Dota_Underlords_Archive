// src: tier1/utlsymbol.cpp / CUtlStringPoolBlock (host.dll:0x2a4510, 0x2a47d0, 0x2a4c10)
// Reconstructed Source 2 Translation Unit: tier1/stringpool_block.cpp (block-allocated string pool)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/utlmemory.h"
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../../include/source2/tier0_memalloc.h"

struct CUtlStringPoolChunk {
    uint32_t m_nCapacity; // +0x00
    uint32_t m_nUsed;     // +0x04
    char* m_pData;        // +0x08
};
static_assert(sizeof(CUtlStringPoolChunk) == 0x10, "CUtlStringPoolChunk size mismatch");

struct CUtlStringPoolChunkMemory {
    CUtlStringPoolChunk* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    ~CUtlStringPoolChunkMemory() {
        Purge();
    }

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & CUtlMemory<CUtlStringPoolChunk>::EXTERNAL_FLAGS) != 0;
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CUtlStringPoolChunkVector {
    int m_Size;
    CUtlStringPoolChunkMemory m_Memory;

    ~CUtlStringPoolChunkVector() {
        Purge();
    }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    CUtlStringPoolChunk& operator[](int i) { return m_Memory.m_pMemory[i]; }
    const CUtlStringPoolChunk& operator[](int i) const { return m_Memory.m_pMemory[i]; }
};
static_assert(sizeof(CUtlStringPoolChunkVector) == 0x18, "CUtlStringPoolChunkVector size mismatch");

class CUtlStringPoolBlock {
public:
    int m_nBlockIndexBits;              // +0x00
    uint32_t m_nBlockIndexMask;         // +0x04
    int m_nOffsetBits;                  // +0x08
    uint32_t m_nOffsetMask;             // +0x0C
    CUtlStringPoolChunkVector m_Blocks; // +0x10
    uint32_t m_nMinBlockSize;           // +0x28

    ~CUtlStringPoolBlock();                                    // src: host.dll:0x2a4510 (222B x3, 5 CHAININFO)
    uint32_t Alloc(uint32_t nBytes);                           // src: host.dll:0x2a45f0
    uint32_t AllocAndCopy(const void* pData, uint32_t nBytes); // src: host.dll:0x2a47d0 (123B x3)
    void Purge();                                              // src: host.dll:0x2a4c10 (140B x3, 5 CHAININFO)

    char* GetString(uint32_t nHandle) const {
        int nBlock = (int)(nHandle >> m_nOffsetBits);
        if (nBlock < 0 || nBlock >= m_Blocks.m_Size)
            return nullptr;
        return m_Blocks[nBlock].m_pData + (nHandle & m_nOffsetMask);
    }
};
static_assert(sizeof(CUtlStringPoolBlock) == 0x30, "CUtlStringPoolBlock size mismatch");

CUtlStringPoolBlock::~CUtlStringPoolBlock() { // src: host.dll:0x2a4510 (222B x3, 5 CHAININFO)
    for (int i = 0; i < m_Blocks.m_Size; ++i) {
        g_pMemAlloc->Free(m_Blocks[i].m_pData);
    }
    m_Blocks.Purge();
}

uint32_t CUtlStringPoolBlock::AllocAndCopy(const void* pData, uint32_t nBytes) { // src: host.dll:0x2a47d0 (123B x3)
    uint32_t nHandle = Alloc(nBytes);
    char* pDest = GetString(nHandle);
    memcpy(pDest, pData, (size_t)nBytes);
    return nHandle;
}

void CUtlStringPoolBlock::Purge() { // src: host.dll:0x2a4c10 (140B x3, 5 CHAININFO)
    for (int i = 0; i < m_Blocks.m_Size; ++i) {
        g_pMemAlloc->Free(m_Blocks.m_Memory.m_pMemory[i].m_pData);
    }
    m_Blocks.Purge();
}
