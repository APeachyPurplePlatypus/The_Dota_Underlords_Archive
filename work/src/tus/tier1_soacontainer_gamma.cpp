// tier1/soacontainer.cpp + tier1/callqueue.h - CCallQueue::ParallelCallQueued, parallel worker, and CSOAContainer::LinearToGamma.
// src: str "lineartogamma" (client.dll:0xc16db0, 1282 B, 3 ch);
//      CCallQueue::ParallelCallQueued (client.dll:0x2cfb60, 448 B) and its parallel worker (client.dll:0x2d0160, 111 B, 3 ch);
//      public Source SDK 2013 public/tier1/callqueue.h and public/vstdlib/jobthread.h.
// Recipe: tier1 / game compatible, toolset 14.29.30148 valve /Ob3 /fp:fast.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>

#define TIER0_TSLIST_INLINE_CTOR
#define TIER1_CALLQUEUE_INLINE_DTOR
#include "source2/interfaces/ithreadpool.h"
#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/callqueue.h"
#include "source2/tier1/soacontainer.h"

extern IThreadPool* g_pSOAThreadPool; // src: client.dll:0x112de18; guess: name

template <typename T>
static inline T SOAMin(T a, T b) {
    return a < b ? a : b;
}

template <typename T>
static inline T SOAMax(T a, T b) {
    return a > b ? a : b;
}

#define CALLQUEUE_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CALLQUEUE_MAX(a, b) ((a) > (b) ? (a) : (b))

// src: client.dll:0x2d0160 (111 B, 3 ch; passed as pfnProcess to CParallelProcessor by CCallQueue::ParallelCallQueued); guess: name
void CallQueueParallelWorker(CCallQueue* pQueue, int* pItem) {
    (void)pItem;
    if (pQueue->m_queue.Count() != 0) {
        pQueue->m_queue.PushItem(nullptr);
        CFunctor* pFunctor;
        while (pQueue->m_queue.PopItem(&pFunctor) && pFunctor != nullptr) {
            if (!pQueue->m_bSkipCall) {
                (*pFunctor)();
            }
            pFunctor->Release();
        }
    }
}

// src: public/vstdlib/jobthread.h CParallelLoopData / CParallelProcessor (client.dll:0x2cfb60, 0x2d51f0); guess: layout names
struct CParallelLoopData {
    CParallelLoopData() : m_pCurrent(nullptr), m_nActive(0), m_nMaxThreads(0x7fffffff) {}

    CCallQueue* m_pContext;                  // +0x00
    void (*m_pfnProcess)(CCallQueue*, int*); // +0x08
    void (*m_pfnInit)(CCallQueue*);          // +0x10
    void (*m_pfnFinish)(CCallQueue*);        // +0x18
    // volatile: atomic pointer exchange via _InterlockedExchangePointer in ParallelCallQueued
    int* volatile m_pCurrent;                // +0x20
    // volatile: read concurrently by worker threads (prevents folding into m_pCurrent init in 0x2cfb60 / 0xc16db0)
    int* volatile m_pLimit;                  // +0x28
    int m_nChunkSize;                        // +0x30
    CInterlockedIntT<int> m_nActive;         // +0x34
    const char* m_pszName;                   // +0x38
    int m_nMaxThreads;                       // +0x40
    bool m_bWaitForAll;                      // +0x44 (guess: name; false in 0x2cfb60)
};
static_assert(sizeof(CParallelLoopData) == 0x48, "CParallelLoopData size");

class CParallelProcessor {
public:
    CParallelProcessor(IThreadPool* pPool) : m_pItems(nullptr), m_nItems(0) {
        if (!pPool) {
            pPool = g_pThreadPool;
        }
        m_pPool = pPool;
        if (pPool) {
            m_nMaxThreads = pPool->NumThreads();
            if (pPool->IsThreadPoolThread()) {
                m_nMaxThreads--;
            }
            if (m_nMaxThreads < 0) {
                m_nMaxThreads = 0;
            }
        } else {
            m_nMaxThreads = 0;
        }
    }

    void Execute(); // src: client.dll:0x2d51f0

    IThreadPool* m_pPool;       // +0x00
    int m_nMaxThreads;          // +0x08
    void* m_pItems;             // +0x10
    int m_nItems;               // +0x18
    CParallelLoopData* m_pData; // +0x20
};
static_assert(sizeof(CParallelProcessor) == 0x28, "CParallelProcessor size");

// src: client.dll:0x2cfb60 (448 B)
void CCallQueue::ParallelCallQueued(const char* pName, IThreadPool* pPool) {
    if (!pPool) {
        pPool = g_pThreadPool;
    }
    int nThreads = 1;
    if (pPool) {
        nThreads = CALLQUEUE_MIN(pPool->NumThreads() + 1, CALLQUEUE_MAX(1, m_queue.Count()));
    }
    m_bInCall = true;
    if (nThreads < 2) {
        if (m_queue.Count() != 0) {
            m_queue.PushItem(nullptr);
            CFunctor* pFunctor;
            while (m_queue.PopItem(&pFunctor) && pFunctor != nullptr) {
                if (!m_bSkipCall) {
                    (*pFunctor)();
                }
                pFunctor->Release();
            }
        }
    } else {
        CParallelLoopData data;
        data.m_pszName = pName;
        data.m_bWaitForAll = false;
        data.m_pContext = this;
        data.m_pfnProcess = &CallQueueParallelWorker;
        data.m_pfnInit = nullptr;
        data.m_pfnFinish = nullptr;
        // volatile: atomic pointer exchange matching CInterlockedPtr<int>::operator=
        _InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&data.m_pCurrent), nullptr);
        data.m_pLimit = static_cast<int*>(nullptr) + static_cast<uint32_t>(nThreads);
        data.m_nChunkSize = -1;
        data.m_nMaxThreads = 0x7fffffff;
        CParallelProcessor proc(pPool);
        proc.m_pData = &data;
        proc.Execute();
    }
    m_bSkipCall = false;
    m_bInCall = false;
}

// src: client.dll:0xc16db0 (1282 B, 3 ch)
void CSOAContainer::LinearToGamma(uint32_t nAttrMask) {
    CCallQueue queue;
    for (int i = 0; i < MAX_SOA_FIELDS; ++i) {
        if (nAttrMask & (1 << i)) {
            for (int nRow = 0; nRow < m_nRows;) {
                int nStep = SOAMax(1, m_nRows / 32);
                int nRem = SOAMin(nStep, m_nRows - nRow);
                queue.QueueCall(this, &CSOAContainer::LinearToGammaSlice, this, i, i, nRow, nRem, 0, m_nSlices);
                nRow += nRem;
            }
        }
    }
    if (m_nThreadingMode == 0) {
        queue.CallQueued();
    } else {
        queue.ParallelCallQueued("lineartogamma", g_pSOAThreadPool);
    }
}
