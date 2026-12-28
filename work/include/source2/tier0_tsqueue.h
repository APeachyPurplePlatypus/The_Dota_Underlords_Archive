#pragma once
// src: public SDK public/tier0/tslist.h CTSQueue; str "CTSQueue<class CFunctor *,0>::CTSQueue" (line 0x354),
//      "CTSQueue: Misaligned queue\n". For units in which the constructor of the free list stays a call
//      (server.dll:0x728570, 0x79b40); tslist_queue.h and w203_tslist.h hold the form with both expanded.
#include <stddef.h>

#include "tier0_threadtools.h"
#include "tier0_tslist_g13.h"

template <class T, int nReserved = 0> // guess: the meaning of the second argument, the instance names print it as 0
class alignas(16) CTSQueue {
public:
    struct Node_t {
        Node_t* pNext;
        T elem;
    };

    CTSQueue() {
        if (reinterpret_cast<size_t>(this) % 16 != 0) {
            UTL_ERROR(TIER0_PATH "tslist.h", 0x354, __FUNCTION__, "CTSQueue: Misaligned queue\n");
        }
        m_Count = 0;
        m_Tail.m_nDepthSeq = 0;
        m_Head.m_nDepthSeq = 0;
        Node_t* pNode = new Node_t; // the list always contains a dummy node
        m_Tail.Next = reinterpret_cast<TSLNodeBase_t*>(pNode);
        m_Head.Next = reinterpret_cast<TSLNodeBase_t*>(pNode);
        pNode->pNext = End();
    }

#ifdef TIER1_CALLQUEUE_INLINE_DTOR
    ~CTSQueue(); // src: public SDK public/tier0/tslist.h (called out-of-line by inline ~CCallQueue in client.dll:0xc14f70, 0xc15830, 0xc16db0)
#endif

    void PushItem(const T& init); // src: client.dll:0x2d01d0, server.dll:0x76b690
    Node_t* Pop();                // src: client.dll:0x2d0370, server.dll:0x76b830
    bool PopItem(T* pResult) {
        Node_t* pNode = Pop();
        if (!pNode)
            return false;
        *pResult = pNode->elem;
        m_FreeNodes.Push(reinterpret_cast<TSLNodeBase_t*>(pNode));
        return true;
    }
    int Count() const { return m_Count; }

    Node_t* End() { return reinterpret_cast<Node_t*>(this); }

    TSLHead_t m_Head;              // +0x00
    TSLHead_t m_Tail;              // +0x10
    CInterlockedIntT<int> m_Count; // +0x20
    alignas(16) CTSListBase m_FreeNodes; // +0x30
};
static_assert(sizeof(CTSQueue<void*>) == 0x40, "CTSQueue size");
