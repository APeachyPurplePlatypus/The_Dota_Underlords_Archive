// src: client.dll:0xa1f7b0 (79 B) and 0xa22950 (79 B) parallel chunk worker loops
// Canonical recipe: gcsdk (MSVC 14.29.30148 --profile valve -- /Iwork/include)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

struct ParallelChunkJob_t {
    void* m_pContext;                                  // +0x00
    void (*m_pfnWork)(void*, void*, int, int);         // +0x08
    void* m_pJobOptions;                               // +0x10
    void* m_pThreadPool;                               // +0x18
    void* m_pItems;                                    // +0x20
    volatile long m_nNextIndex;                        // +0x28 // volatile: atomic cursor for _InterlockedExchangeAdd
    int m_nTotalCount;                                 // +0x2c
    int m_nChunkSize;                                  // +0x30
};
static_assert(offsetof(ParallelChunkJob_t, m_nNextIndex) == 0x28, "m_nNextIndex offset");
static_assert(offsetof(ParallelChunkJob_t, m_nTotalCount) == 0x2c, "m_nTotalCount offset");
static_assert(offsetof(ParallelChunkJob_t, m_nChunkSize) == 0x30, "m_nChunkSize offset");

struct ParallelJobInner_t {
    void* m_pVtable;            // +0x00
    void* m_pOwner;             // +0x08
    void* m_pScheduler;         // +0x10
    void* m_pQueueNode;         // +0x18
    ParallelChunkJob_t* m_pJob; // +0x20
};
static_assert(offsetof(ParallelJobInner_t, m_pJob) == 0x20, "m_pJob offset");

struct ParallelJobWrapperIndirect_t {
    void* m_pVtable;             // +0x00
    void* m_pOwner;              // +0x08
    ParallelJobInner_t* m_pInner;// +0x10
};
static_assert(offsetof(ParallelJobWrapperIndirect_t, m_pInner) == 0x10, "m_pInner offset");

struct ParallelJobWrapperDirect_t {
    void* m_pVtable;            // +0x00
    void* m_pOwner;             // +0x08
    void* m_pScheduler;         // +0x10
    void* m_pQueueNode;         // +0x18
    ParallelChunkJob_t* m_pJob; // +0x20
};
static_assert(offsetof(ParallelJobWrapperDirect_t, m_pJob) == 0x20, "m_pJob offset");

// src: guess - execute parallel chunk loop through indirect job pointer (client.dll:0xa1f7b0)
void RunParallelChunkJobIndirect(ParallelJobWrapperIndirect_t* pWrapper) {
    ParallelChunkJob_t* pJob = pWrapper->m_pInner->m_pJob;
    for (;;) {
        int nStart = _InterlockedExchangeAdd(&pJob->m_nNextIndex, pJob->m_nChunkSize);
        if (nStart >= pJob->m_nTotalCount) {
            break;
        }
        int nRemain = pJob->m_nTotalCount - nStart;
        int nCount = (pJob->m_nChunkSize < nRemain) ? pJob->m_nChunkSize : nRemain;
        pJob->m_pfnWork(pJob->m_pContext, pJob->m_pItems, nStart, nCount);
    }
}

// src: guess - execute parallel chunk loop through direct job pointer (client.dll:0xa22950)
void RunParallelChunkJobDirect(ParallelJobWrapperDirect_t* pWrapper) {
    ParallelChunkJob_t* pJob = pWrapper->m_pJob;
    for (;;) {
        int nStart = _InterlockedExchangeAdd(&pJob->m_nNextIndex, pJob->m_nChunkSize);
        if (nStart >= pJob->m_nTotalCount) {
            break;
        }
        int nRemain = pJob->m_nTotalCount - nStart;
        int nCount = (pJob->m_nChunkSize < nRemain) ? pJob->m_nChunkSize : nRemain;
        pJob->m_pfnWork(pJob->m_pContext, pJob->m_pItems, nStart, nCount);
    }
}
