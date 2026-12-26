// Cross-DLL reloc-aware twins batch 17 - GCSDK domain (gem-w2 r10)
// Canonical recipe: gcsdk (14.29.30148, valve profile, flags: /Iwork/include)
// Zero shared header edits.
//
// Groups:
//   1. client.dll:0xa98730 / server.dll:0xb53870  (268 B x 2 = 536 B) CTSQueue::PopItem (lock cmpxchg16b)
//   2. client.dll:0xa97f00 / server.dll:0xb53040  (167 B x 2 = 334 B) lock-free pool allocator

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

namespace GCSDK {

struct TSLNodeBase_t {
    TSLNodeBase_t* m_pNext; // +0x00
    void* m_pData;          // +0x08
};

struct alignas(16) TSLHead_t {
    union {
        struct {
            TSLNodeBase_t* m_pNext; // +0x00
            uint32_t m_nDepthSeq;   // +0x08 (low 16: depth, high 16: sequence)
            uint32_t m_nPadding;    // +0x0C
        } value;
        struct {
            int64_t low;
            int64_t high;
        } raw;
        __m128i value64x2;
    };
};
static_assert(sizeof(TSLHead_t) == 16, "TSLHead_t size");

struct CTSQueueBase {
    uint8_t m_Reserved00[0x20];
    uint32_t m_nCount;     // +0x20
    uint8_t m_Reserved24[0x0C];
    TSLHead_t m_FreeNodes; // +0x30

    TSLNodeBase_t* PopHeadNode();

    // src: guess - lock-free queue pop item (client.dll:0xa98730 / server.dll:0xb53870)
    bool PopItem(void** ppItem);
};
static_assert(offsetof(CTSQueueBase, m_nCount) == 0x20, "m_nCount offset");
static_assert(offsetof(CTSQueueBase, m_FreeNodes) == 0x30, "m_FreeNodes offset");

bool CTSQueueBase::PopItem(void** ppItem) {
    TSLNodeBase_t* pNode = PopHeadNode();
    if (!pNode) {
        return false;
    }
    *ppItem = pNode->m_pData;

    TSLHead_t oldHead;
    TSLHead_t newHead;
    oldHead.value64x2 = _mm_loadu_si128(&m_FreeNodes.value64x2);
    pNode->m_pNext = oldHead.value.m_pNext;
    newHead.value.m_pNext = pNode;
    newHead.value.m_nDepthSeq = oldHead.value.m_nDepthSeq + 0x10001u;
    newHead.value.m_nPadding = 0;

    if (!_InterlockedCompareExchange128(
            // volatile: required by _InterlockedCompareExchange128 intrinsic for atomic lock-free head
            reinterpret_cast<volatile __int64*>(&m_FreeNodes),
            newHead.raw.high,
            newHead.raw.low,
            &oldHead.raw.low)) {
        _m_prefetchw(&m_FreeNodes);
        do {
            _mm_pause();
            oldHead.value64x2 = _mm_loadu_si128(&m_FreeNodes.value64x2);
            pNode->m_pNext = oldHead.value.m_pNext;
            newHead.value.m_pNext = pNode;
            newHead.value.m_nDepthSeq = oldHead.value.m_nDepthSeq + 0x10001u;
            newHead.value.m_nPadding = 0;
        } while (!_InterlockedCompareExchange128(
            // volatile: required by _InterlockedCompareExchange128 intrinsic for atomic lock-free head
            reinterpret_cast<volatile __int64*>(&m_FreeNodes),
            newHead.raw.high,
            newHead.raw.low,
            &oldHead.raw.low));
    }
    return true;
}

class CTSPoolBase {
public:
    virtual ~CTSPoolBase() = default;
    virtual void Slot1() = 0;
    virtual void* AllocBacking() = 0;
    virtual void FreeBacking(void* pItem) = 0;

    CTSQueueBase* m_pQueue;    // +0x08
    // volatile: atomic counter updated via _InterlockedIncrement
    volatile long m_nPopped;   // +0x10
    // volatile: atomic counter updated via _InterlockedIncrement
    volatile long m_nAllocs;   // +0x14
    // volatile: atomic counter updated via _InterlockedIncrement
    volatile long m_nReturns;  // +0x18
    uint32_t m_nLowWatermark;  // +0x1C
    uint32_t m_nHighWatermark; // +0x20

    // src: guess - lock-free pool alloc with trimming (client.dll:0xa97f00 / server.dll:0xb53040)
    void* Alloc();
};
static_assert(offsetof(CTSPoolBase, m_pQueue) == 0x08, "m_pQueue offset");
static_assert(offsetof(CTSPoolBase, m_nLowWatermark) == 0x1C, "m_nLowWatermark offset");
static_assert(offsetof(CTSPoolBase, m_nHighWatermark) == 0x20, "m_nHighWatermark offset");

void* CTSPoolBase::Alloc() {
    void* pItem;
    if (m_pQueue->PopItem(&pItem) && pItem != nullptr) {
        _InterlockedIncrement(&m_nPopped);
        uint32_t nCount = m_pQueue->m_nCount;
        if (nCount > m_nHighWatermark ||
            (nCount > m_nLowWatermark && (m_nPopped % 6) == 0)) {
            void* pExtra;
            if (m_pQueue->PopItem(&pExtra) && pExtra != nullptr) {
                FreeBacking(pExtra);
            }
        }
        _InterlockedIncrement(&m_nReturns);
        return pItem;
    }
    _InterlockedIncrement(&m_nAllocs);
    pItem = AllocBacking();
    _InterlockedIncrement(&m_nReturns);
    return pItem;
}

} // namespace GCSDK
