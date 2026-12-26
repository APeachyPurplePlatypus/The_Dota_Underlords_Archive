// src: guess - drain queued work items using lock-free atomic counters (client.dll:0x7e87b0, 0x7e8890)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

class CWorkItem;

class CWorkQueue {
public:
    void ProcessItem(CWorkItem* pItem); // client.dll:0x7a3160

    uint8_t m_Header[0x70];   // +0x00..+0x70 // RULE-EXCEPTION: filler-member, opaque queue header
    int32_t m_nTotalItems;    // +0x70
    uint32_t m_nReserved74;   // +0x74
    CWorkItem** m_ppItems;    // +0x78
    uint64_t m_nReserved80;   // +0x80
    // volatile: lock xadd [rbx+0x88], eax atomic work-index counter
    volatile long m_nNextIdx; // +0x88
    // volatile: lock xadd [rbx+0x8c], edi atomic ready-count read
    volatile long m_nReadyIdx; // +0x8c

    void DrainWorkItems() {
        int nTotal = m_nTotalItems;
        int nIdx = _InterlockedExchangeAdd(&m_nNextIdx, 1);
        do {
            int nReady = _InterlockedExchangeAdd(&m_nReadyIdx, 0);
            while (nIdx < nReady) {
                ProcessItem(m_ppItems[nIdx]);
                nIdx = _InterlockedExchangeAdd(&m_nNextIdx, 1);
            }
        } while (nIdx < nTotal);
    }
};
static_assert(offsetof(CWorkQueue, m_nTotalItems) == 0x70, "m_nTotalItems offset");
static_assert(offsetof(CWorkQueue, m_ppItems) == 0x78, "m_ppItems offset");
static_assert(offsetof(CWorkQueue, m_nNextIdx) == 0x88, "m_nNextIdx offset");
static_assert(offsetof(CWorkQueue, m_nReadyIdx) == 0x8c, "m_nReadyIdx offset");

struct CWorkQueueHolder {
    CWorkQueue* m_pQueue; // +0x00
};

struct CWorkQueueRef {
    void* m_pOwner;           // +0x00
    void* m_pContext;         // +0x08
    CWorkQueueHolder* m_pRef; // +0x10
};

struct CWorkContext {
    void* m_pField00;          // +0x00
    void* m_pField08;          // +0x08
    void* m_pField10;          // +0x10
    void* m_pField18;          // +0x18
    CWorkQueueRef* m_pQueueRef; // +0x20
};

struct CWorkDispatch {
    void* m_pField00;       // +0x00
    void* m_pField08;       // +0x08
    CWorkContext* m_pCtx;   // +0x10

    void RunNested();
};

struct CWorkDispatchDirect {
    void* m_pField00;          // +0x00
    void* m_pField08;          // +0x08
    void* m_pField10;          // +0x10
    void* m_pField18;          // +0x18
    CWorkQueueRef* m_pQueueRef; // +0x20

    void RunDirect();
};

void CWorkDispatch::RunNested() {
    m_pCtx->m_pQueueRef->m_pRef->m_pQueue->DrainWorkItems();
}

void CWorkDispatchDirect::RunDirect() {
    m_pQueueRef->m_pRef->m_pQueue->DrainWorkItems();
}
