// src: guess - Source 2 tier1 block allocator constructor (host.dll:0x2a4180, server.dll:0xbecd50, client.dll:0xc06500)
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlvector.h"

struct CUtlStringPoolChunk_r18 {
    uint32_t m_nCapacity; // +0x00
    uint32_t m_nUsed;     // +0x04
    char* m_pData;        // +0x08
};
static_assert(sizeof(CUtlStringPoolChunk_r18) == 0x10, "CUtlStringPoolChunk_r18 size mismatch");

// src: public SDK CUtlMemoryBlockAllocator (neighbor of tier1_stringpool_block.cpp host.dll:0x2a4510, 0x2a4c10)
class CUtlMemoryBlockAllocator_r18 {
public:
    int m_nBlockIndexBits;                        // +0x00
    int m_nBlockIndexMask;                        // +0x04
    int m_nBlockShift;                            // +0x08
    int m_nBlockMask;                             // +0x0C
    CUtlVector<CUtlStringPoolChunk_r18> m_Blocks; // +0x10
    uint32_t m_nMinBlockSize;                     // +0x28

    CUtlMemoryBlockAllocator_r18(int nInitBlocks, uint32_t nMinBlockSize);
};
static_assert(sizeof(CUtlMemoryBlockAllocator_r18) == 0x30, "CUtlMemoryBlockAllocator_r18 size mismatch");

// src: guess - CUtlMemoryBlockAllocator ctor (host.dll:0x2a4180, 163 B, 3-DLL twin)
CUtlMemoryBlockAllocator_r18::CUtlMemoryBlockAllocator_r18(int nInitBlocks, uint32_t nMinBlockSize)
    : m_nBlockIndexBits(11)
    , m_nBlockIndexMask(0x7ff)
    , m_nBlockShift(21)
    , m_nBlockMask(0x1fffff)
    , m_nMinBlockSize(0x800)
{
    m_Blocks.EnsureCapacity(nInitBlocks);
    m_nMinBlockSize = nMinBlockSize;
}
