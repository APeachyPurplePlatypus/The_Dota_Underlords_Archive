// src: public Source SDK 2013 public/tier0/tslist.h CTSQueue::~CTSQueue (Purge + dummy node delete + ~CTSListBase Detach)
//      server.dll:0xb57e80 / client.dll:0xaa5120 (603 B x2, 1CH; called by ~CWorkThreadPool on CTSQueue<GCSDK::CWorkItem*, 0>*)
// Recipe: gcsdk area, toolset 14.29.30148 valve (no extra flags).

#include <emmintrin.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#define TIER1_CALLQUEUE_INLINE_DTOR
#include "source2/tier0_fastmutex.h"
#include "source2/tier0_tsqueue.h"

namespace GCSDK {
class CWorkItem; // src: RTTI GCSDK::CWorkItem (CTSQueue<GCSDK::CWorkItem*, 0>::CTSQueue at client.dll:0xaa4e80)
}

inline TSLNodeBase_t* CTSListBase::Pop() {
    union alignas(16) HeadWord_t {
        struct {
            TSLNodeBase_t* Next;
            uint32_t DepthAndSequence;
            uint32_t HighZero;
        } value;
        int64_t raw[2];
        __m128i value64x2;
    };
    HeadWord_t oldHead, newHead;
    for (;;) {
        __m128i oldVal = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&m_Head));
        ThreadMemoryBarrier();
        TSLNodeBase_t* pNext = reinterpret_cast<TSLNodeBase_t*>(_mm_cvtsi128_si64(oldVal));
        if (!pNext) {
            return nullptr;
        }
        newHead.value.Next = pNext->Next;
        __m128i hi = _mm_srli_si128(oldVal, 8);
        ThreadMemoryBarrier();
        uint32_t ds = static_cast<uint32_t>(_mm_cvtsi128_si32(hi));
        oldHead.value64x2 = oldVal;
        newHead.value.HighZero = 0;
        newHead.value.DepthAndSequence = ds - 1;
        // volatile: parameter type of _InterlockedCompareExchange128
        if (_InterlockedCompareExchange128(reinterpret_cast<volatile int64_t*>(&m_Head), newHead.raw[1], newHead.raw[0], &oldHead.raw[0]) == 1) {
            return pNext;
        }
        _mm_pause();
    }
}

inline TSLNodeBase_t* CTSListBase::Detach() {
    union alignas(16) HeadWord_t {
        struct {
            TSLNodeBase_t* Next;
            uint32_t DepthAndSequence;
            uint32_t HighZero;
        } value;
        int64_t raw[2];
        __m128i value64x2;
    };
    HeadWord_t oldHead, newHead;
    ThreadMemoryBarrier();
    newHead.value.HighZero = 0;
    do {
        _mm_pause();
        __m128i oldVal = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&m_Head));
        ThreadMemoryBarrier();
        TSLNodeBase_t* pNext = reinterpret_cast<TSLNodeBase_t*>(_mm_cvtsi128_si64(oldVal));
        if (!pNext) {
            return nullptr;
        }
        __m128i hi = _mm_srli_si128(oldVal, 8);
        oldHead.value64x2 = oldVal;
        ThreadMemoryBarrier();
        uint32_t ds = static_cast<uint32_t>(_mm_cvtsi128_si32(hi));
        newHead.value.DepthAndSequence = ds & 0xFFFF0000u;
        newHead.value.Next = nullptr;
        // volatile: parameter type of _InterlockedCompareExchange128
    } while (_InterlockedCompareExchange128(reinterpret_cast<volatile int64_t*>(&m_Head), newHead.raw[1], newHead.raw[0], &oldHead.raw[0]) != 1);
    return oldHead.value.Next;
}

template <class T, int nReserved>
static inline bool CTSQueue_PopNode(CTSQueue<T, nReserved>* pQueue, typename CTSQueue<T, nReserved>::Node_t** ppNode) {
    typedef typename CTSQueue<T, nReserved>::Node_t Node_t;
    struct NodeLinkOps {
        union alignas(16) NodeLink_t {
            struct {
                Node_t* pNode;
                int64_t sequence;
            } value;
            int64_t raw[2];
            __m128i value64x2;
        };

        // volatile: atomic CAS target for Michael-Scott queue head/tail link
        static inline bool InterlockedAssignNode(volatile NodeLink_t* pDest, const NodeLink_t& oldVal, Node_t* pNewNode, int64_t newSeq) {
            NodeLink_t cur;
            cur.value64x2 = oldVal.value64x2;
            // volatile: parameter type of _InterlockedCompareExchange128
            return _InterlockedCompareExchange128(reinterpret_cast<volatile int64_t*>(pDest), newSeq, reinterpret_cast<int64_t>(pNewNode), &cur.raw[0]) == 1;
        }
    };

    typedef typename NodeLinkOps::NodeLink_t NodeLink_t;

    // volatile: Michael-Scott lock-free queue head/tail links modified concurrently by other threads
    volatile NodeLink_t* volatile pHead = reinterpret_cast<volatile NodeLink_t*>(&pQueue->m_Head);
    // volatile: concurrent tail link pointer
    volatile NodeLink_t* volatile pTail = reinterpret_cast<volatile NodeLink_t*>(&pQueue->m_Tail);
    // volatile: concurrent head sequence counter
    volatile int64_t* volatile pHeadSeq = &pQueue->m_Head.m_nDepthSeq;
    // volatile: cached tail link pointer for consistency check
    volatile NodeLink_t* pTailLocal = pTail;

    for (;;) {
        NodeLink_t head;
        head.value.sequence = *pHeadSeq;
        int64_t tailSeq = pTail->value.sequence;
        ThreadMemoryBarrier();
        head.value.pNode = reinterpret_cast<Node_t*>(pQueue->m_Head.Next);
        Node_t* pNext = head.value.pNode->pNext;
        ThreadMemoryBarrier();
        if (head.value.sequence != *pHeadSeq) {
            continue;
        }
        if (pNext == pQueue->End()) {
            return false;
        }
        if (head.value.pNode == pTailLocal->value.pNode) {
            NodeLink_t tail;
            tail.value.pNode = head.value.pNode;
            tail.value.sequence = tailSeq;
            ThreadMemoryBarrier();
            // volatile: concurrent tail link CAS target
            NodeLinkOps::InterlockedAssignNode(reinterpret_cast<volatile NodeLink_t*>(&pQueue->m_Tail), tail, pNext, tail.value.sequence + 1);
            continue;
        }
        T elem = pNext->elem;
        if (NodeLinkOps::InterlockedAssignNode(pHead, head, pNext, head.value.sequence + 1)) {
            --pQueue->m_Count;
            head.value.pNode->elem = elem;
            *ppNode = head.value.pNode;
            return true;
        }
    }
}

template <class T, int nReserved>
CTSQueue<T, nReserved>::~CTSQueue() {
    Node_t* pNode;
    while (CTSQueue_PopNode(this, &pNode)) {
        delete pNode;
    }
    while ((pNode = reinterpret_cast<Node_t*>(m_FreeNodes.Pop())) != nullptr) {
        delete pNode;
    }
    Node_t* pDummy = reinterpret_cast<Node_t*>(m_Head.Next);
    m_Tail.m_nDepthSeq = 0;
    m_Head.m_nDepthSeq = 0;
    delete pDummy;
    m_Head.Next = nullptr;
    m_Tail.Next = nullptr;
    m_FreeNodes.Detach();
}

template CTSQueue<GCSDK::CWorkItem*, 0>::~CTSQueue();
