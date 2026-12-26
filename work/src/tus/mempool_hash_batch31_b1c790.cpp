// src: guess - CUtlMemoryPool-backed 32-bucket structure constructor
#include <intrin.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"

class CUtlMemoryPool {
public:
    CUtlMemoryPool(int nBlockSize, int nBlocksPerBlob, int nAlignment, int nGrowMode, const char* pszAllocOwner);

private:
    int m_nBlockSize;         // +0x00
    int m_nBlocksPerBlob;     // +0x04
    int m_nGrowMode;          // +0x08
    int m_nBlocksAllocated;   // +0x0c
    int m_nPeakAlloc;         // +0x10
    int m_nAlignment;         // +0x14
    void* m_pBlobHead;        // +0x18
    void* m_pBlobTail;        // +0x20
    void* m_pFreeHead;        // +0x28
    void* m_pFreeTail;        // +0x30
};

static_assert(sizeof(CUtlMemoryPool) == 0x38, "CUtlMemoryPool size");

struct BucketLockState {
    bool m_bDirty;                // +0x00 (struct +0x138)
    // volatile: atomic counter initialized via _InterlockedExchange (server.dll:0xb1c7c4)
    volatile long m_nCount;       // +0x04 (struct +0x13c)

    BucketLockState() : m_nCount(0) {
        _InterlockedExchange(&m_nCount, 0);
        (void)m_nCount;
        m_bDirty = false;
    }
};

struct BucketTable {
    CUtlMemoryPool m_pool;        // +0x00
    void* m_buckets[32];          // +0x38
    BucketLockState m_state;      // +0x138

    BucketTable()
        : m_pool(0x28, 4, 8, 2, nullptr)
    {
        for (int i = 0; i < 32; ++i) {
            m_buckets[i] = nullptr;
        }
    }
};

struct BucketPoolState {
    BucketTable m_table;          // +0x00
    CUtlVector<void*> m_vecA;     // +0x140
    CUtlVector<void*> m_vecB;     // +0x158
    CUtlVector<void*> m_vecC;     // +0x170

    BucketPoolState();
};

BucketPoolState::BucketPoolState()
{
}
