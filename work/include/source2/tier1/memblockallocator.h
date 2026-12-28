#pragma once
// src: public tier1/memblockallocator.h (CUtlMemoryBlockAllocator: paged string storage addressed by 32-bit handles). Layout and
//      the page test of GetBlock: server.dll:0x9da201 (symbol table find), 0x9da65e. The library file
//      work/src/tus/tier1_stringpool_block.cpp records the out-of-line members of the same class under the stand-in name
//      CUtlStringPoolBlock.
#include <stddef.h>
#include <stdint.h>

#include "utlvector.h"

typedef uint32_t MemBlockHandle_t;

class CUtlMemoryBlockAllocator {
public:
    CUtlMemoryBlockAllocator(int nInitPages, unsigned int nPageSize); // server.dll:0xbecd50, client.dll:0xc06500
    MemBlockHandle_t Alloc(uint32_t nSize);                           // src: public/tier1/memblockallocator.h, server.dll:0xbed380, client.dll:0xc06b30

    void* GetBlock(MemBlockHandle_t handle) const {
        int nPageIndex = handle >> m_nPageIndexShift;
        uint32_t nBlockOffset = handle & m_nBlockOffsetMask;
        if (nPageIndex >= 0 && nPageIndex < m_MemPages.Count())
            return &m_MemPages.Base()[nPageIndex].m_pMemory[nBlockOffset];
        return nullptr;
    }

private:
    struct MemPage_t {
        uint32_t m_nTotalSize; // +0x00
        uint32_t m_nUsedSize;  // +0x04
        uint8_t* m_pMemory;    // +0x08
    };

    uint32_t m_nMaxPagesExp;          // +0x00
    uint32_t m_nPageIndexMask;        // +0x04
    uint32_t m_nPageIndexShift;       // +0x08
    uint32_t m_nBlockOffsetMask;      // +0x0c
    CUtlVector<MemPage_t> m_MemPages; // +0x10
    uint32_t m_nPageSize;             // +0x28
    int32_t m_eRawAllocatorType;      // +0x2c
};
static_assert(sizeof(CUtlMemoryBlockAllocator) == 0x30, "CUtlMemoryBlockAllocator size");
