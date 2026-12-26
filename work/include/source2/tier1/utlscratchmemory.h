#pragma once
// Public Source 2 SDK tier1/utlscratchmemory.h (declaration subset): a pool of chained memory blocks that is
// reset as a whole.
// src: server.dll:0xbed1b0 / client.dll:0xc06960 (FreeAll: frees every block except the embedded first one and
//      restores its free byte count; recorded earlier under the stand-in name CUtlBlockPool::ResetBlocks,
//      work/src/tus/tier1_kv_pool_p26.cpp), server.dll:0xbed8f0 (AllocAligned).
#include <stddef.h>
#include <stdint.h>

class CUtlScratchMemoryPool {
public:
    struct MemoryBlock_t {
        MemoryBlock_t* m_pNext;   // +0x00
        int m_nBytesFree;         // +0x08
        int m_nTotalBytes;        // +0x0c guess: name (FreeAll sets m_nBytesFree = m_nTotalBytes - 32)
        bool m_bSkipDeallocation; // +0x10
    };

#ifdef SOURCE2_SCRATCH_MEMORY_POOL_SDK_CONSTRUCTOR
    // src: public SDK, server.dll:0xbecff0. Behind a macro, because 1,905 recorded units include this file.
    CUtlScratchMemoryPool(int nGrowSize, int nUserMemorySize = 0, void* pUserMemory = 0, bool bSearchAllBlocks = true);
#endif
    ~CUtlScratchMemoryPool() { FreeAll(); }

    void* AllocAligned(int nSizeInBytes, int nAlignment);
    void FreeAll();

    MemoryBlock_t* m_pFirstBlock; // +0x00
    int m_nBlockSize;             // +0x08
    bool m_bSearchAllBlocks;      // +0x0c
};
static_assert(sizeof(CUtlScratchMemoryPool) == 0x10, "CUtlScratchMemoryPool size mismatch");
