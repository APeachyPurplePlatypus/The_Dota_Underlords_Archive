#pragma once
// src: public SDK public/mempool.h (CUtlMemoryPool, CMemoryPoolMT); constructor client.dll:0xc065b0, destructor 0xc068d0.
#include <stdint.h>

#include "../tier0_threadtools.h"

class CUtlMemoryPool {
public:
    CUtlMemoryPool(int nBlockSize, int nBlocksPerBlob, int nAlignment, int nGrowMode, const char* pszAllocOwner = nullptr); // client.dll:0xc065b0
    ~CUtlMemoryPool();                                                                                                       // client.dll:0xc068d0

    // As in work/src/tus/mempool_hash_batch31_b1c790.cpp, which holds the constructor's expansion.
    int m_nBlockSize;       // +0x00
    int m_nBlocksPerBlob;   // +0x04
    int m_nGrowMode;        // +0x08
    int m_nBlocksAllocated; // +0x0c
    int m_nPeakAlloc;       // +0x10
    int m_nAlignment;       // +0x14
    void* m_pBlobHead;      // +0x18
    void* m_pBlobTail;      // +0x20
    void* m_pFreeHead;      // +0x28
    void* m_pFreeTail;      // +0x30
};
static_assert(sizeof(CUtlMemoryPool) == 0x38, "CUtlMemoryPool size");

class CMemoryPoolMT : public CUtlMemoryPool {
public:
    CMemoryPoolMT(int nBlockSize, int nBlocksPerBlob, int nAlignment, int nGrowMode, const char* pszAllocOwner = nullptr)
        : CUtlMemoryPool(nBlockSize, nBlocksPerBlob, nAlignment, nGrowMode, pszAllocOwner) {}

    void* Alloc(); // client.dll:0xc06d10

    CThreadMutex m_mutex; // +0x38
};
