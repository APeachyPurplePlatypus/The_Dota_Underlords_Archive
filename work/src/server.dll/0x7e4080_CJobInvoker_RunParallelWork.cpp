// src: disasm (server.dll:0x7e4080, 110 B)
#include <cstdint>
#include <intrin.h>

struct CWorkItem24_7e4080 {
    uint64_t m_aData[3];
    void Process();
};
static_assert(sizeof(CWorkItem24_7e4080) == 24, "size");

struct CWorkList_7e4080 {
    uint64_t m_pVtable;
    uint64_t m_pOwner;
    uint64_t m_pAllocContext;
    int16_t m_nCount;
    int16_t m_nAllocated;
    uint32_t m_nFlags;
    CWorkItem24_7e4080* m_pItems;

    CWorkItem24_7e4080* Base() { return (m_nAllocated == 0) ? nullptr : m_pItems; }
};
static_assert(__builtin_offsetof(CWorkList_7e4080, m_nCount) == 0x18, "count");
static_assert(__builtin_offsetof(CWorkList_7e4080, m_nAllocated) == 0x1a, "alloc");
static_assert(__builtin_offsetof(CWorkList_7e4080, m_pItems) == 0x20, "items");

struct CParallelJobState_7e4080 {
    CWorkList_7e4080* m_pList;
    // volatile: interlocked work-stealing index counter
    volatile long* m_pNextIndex;
};

struct CJobPayload_7e4080 {
    uint64_t m_nField00;
    uint64_t m_nField08;
    CParallelJobState_7e4080* m_pState;
};

struct CJobInvoker_7e4080 {
    uint64_t m_aFields[4];
    CJobPayload_7e4080* m_pPayload;

    void RunParallelWork();
};
static_assert(__builtin_offsetof(CJobInvoker_7e4080, m_pPayload) == 0x20, "payload");

struct CJobInvokerWrap_7e3c80 {
    uint64_t m_nField00;
    uint64_t m_nField08;
    CJobInvoker_7e4080* m_pInner;

    void RunParallelWorkWrapped();
};
static_assert(__builtin_offsetof(CJobInvokerWrap_7e3c80, m_pInner) == 0x10, "inner");

void CJobInvoker_7e4080::RunParallelWork() {
    CParallelJobState_7e4080* pState = m_pPayload->m_pState;
    int32_t nCount = pState->m_pList->m_nCount;
    while (true) {
        int32_t nIdx = _InterlockedExchangeAdd(pState->m_pNextIndex, 1);
        if (nIdx >= nCount) {
            break;
        }
        pState->m_pList->Base()[nIdx].Process();
    }
}

void CJobInvokerWrap_7e3c80::RunParallelWorkWrapped() {
    CParallelJobState_7e4080* pState = m_pInner->m_pPayload->m_pState;
    int32_t nCount = pState->m_pList->m_nCount;
    while (true) {
        int32_t nIdx = _InterlockedExchangeAdd(pState->m_pNextIndex, 1);
        if (nIdx >= nCount) {
            break;
        }
        pState->m_pList->Base()[nIdx].Process();
    }
}
