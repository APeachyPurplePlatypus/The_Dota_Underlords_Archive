// tier0/tslist.h - CTSListBase::Push and CTSQueue<CFunctor*, 0>::Pop out-of-line instantiations.
// src: public Source SDK 2013 public/tier0/tslist.h;
//      CTSListBase::Push: client.dll:0x2f65f0 / server.dll:0x781b30 (212 B x2, 0 relocs);
//      CTSQueue<CFunctor*, 0>::Pop: client.dll:0x2d0370 / server.dll:0x76b830 (271 B x2, 0 relocs).
// Recipe: game area, toolset 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include <emmintrin.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_fastmutex.h"
#include "source2/tier0_tsqueue.h"
#include "source2/tier1/functors.h"

// src: public/tier0/tslist.h CTSListBase::Push (client.dll:0x2f65f0, server.dll:0x781b30, 212 B)
TSLNodeBase_t* CTSListBase::Push(TSLNodeBase_t* pNode) {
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
    __m128i oldVal = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&m_Head));
    TSLNodeBase_t* pOldNext = reinterpret_cast<TSLNodeBase_t*>(_mm_cvtsi128_si64(oldVal));
    pNode->Next = pOldNext;
    ThreadMemoryBarrier();
    __m128i hi = _mm_srli_si128(oldVal, 8);
    uint32_t ds = static_cast<uint32_t>(_mm_cvtsi128_si32(hi));
    newHead.value.Next = pNode;
    newHead.value.DepthAndSequence = ds + 0x10001u;
    newHead.value.HighZero = 0;
    ThreadMemoryBarrier();
    oldHead.value64x2 = oldVal;
    // volatile: parameter type of _InterlockedCompareExchange128
    if (_InterlockedCompareExchange128(reinterpret_cast<volatile int64_t*>(&m_Head), newHead.raw[1], newHead.raw[0], &oldHead.raw[0]) != 1) {
        for (;;) {
            _mm_pause();
            oldVal = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&m_Head));
            pOldNext = reinterpret_cast<TSLNodeBase_t*>(_mm_cvtsi128_si64(oldVal));
            pNode->Next = pOldNext;
            ThreadMemoryBarrier();
            hi = _mm_srli_si128(oldVal, 8);
            ds = static_cast<uint32_t>(_mm_cvtsi128_si32(hi));
            newHead.value.Next = pNode;
            newHead.value.DepthAndSequence = ds + 0x10001u;
            newHead.value.HighZero = 0;
            ThreadMemoryBarrier();
            oldHead.value64x2 = oldVal;
            // volatile: parameter type of _InterlockedCompareExchange128
            if (_InterlockedCompareExchange128(reinterpret_cast<volatile int64_t*>(&m_Head), newHead.raw[1], newHead.raw[0], &oldHead.raw[0]) == 1) {
                break;
            }
        }
    }
    return pOldNext;
}

// src: public/tier0/tslist.h CTSQueue::Pop (client.dll:0x2d0370, server.dll:0x76b830, 271 B)
template <class T, int nReserved>
typename CTSQueue<T, nReserved>::Node_t* CTSQueue<T, nReserved>::Pop() {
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
    volatile NodeLink_t* volatile pHead = reinterpret_cast<volatile NodeLink_t*>(&m_Head);
    // volatile: concurrent tail link pointer
    volatile NodeLink_t* volatile pTail = reinterpret_cast<volatile NodeLink_t*>(&m_Tail);
    // volatile: concurrent head sequence counter
    volatile int64_t* volatile pHeadSeq = &m_Head.m_nDepthSeq;
    // volatile: cached tail link pointer for consistency check
    volatile NodeLink_t* pTailLocal = pTail;

    for (;;) {
        NodeLink_t head;
        head.value.sequence = *pHeadSeq;
        int64_t tailSeq = pTail->value.sequence;
        ThreadMemoryBarrier();
        head.value.pNode = reinterpret_cast<Node_t*>(m_Head.Next);
        ThreadMemoryBarrier();
        Node_t* pNext = head.value.pNode->pNext;
        ThreadMemoryBarrier();
        if (head.value.sequence != *pHeadSeq) {
            continue;
        }
        if (pNext == End()) {
            return nullptr;
        }
        if (head.value.pNode == pTailLocal->value.pNode) {
            NodeLink_t tail;
            tail.value.pNode = head.value.pNode;
            tail.value.sequence = tailSeq;
            ThreadMemoryBarrier();
            // volatile: concurrent tail link CAS target
            NodeLinkOps::InterlockedAssignNode(reinterpret_cast<volatile NodeLink_t*>(&m_Tail), tail, pNext, tail.value.sequence + 1);
            continue;
        }
        T elem = pNext->elem;
        if (NodeLinkOps::InterlockedAssignNode(pHead, head, pNext, head.value.sequence + 1)) {
            --m_Count;
            head.value.pNode->elem = elem;
            return head.value.pNode;
        }
    }
}

template CTSQueue<CFunctor*, 0>::Node_t* CTSQueue<CFunctor*, 0>::Pop();
