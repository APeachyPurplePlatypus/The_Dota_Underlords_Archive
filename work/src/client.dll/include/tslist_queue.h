#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier0\tslist.h` (CTSListBase / CTSQueue, public/tier0/tslist.h)
// Own copy of the tier0 tslist classes with the constructors written inline (as in the original header), for the
// translation units where the shipped binary inlines CTSListBase::CTSListBase into the CTSQueue constructor
// (client.dll:0xaa4e80). Do not include together with source2/tier0_tslist_g13.h (that header declares the
// out-of-line CTSListBase constructor used by the other instances).
#include <stddef.h>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include "../../../include/source2/tier1/utlmemory.h"

#define TIER0_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier0\\"

struct TSLNodeBase_t {
    TSLNodeBase_t* Next;
};

struct TSLHead_t {
    TSLNodeBase_t* Next;
    int64_t m_nDepthSeq;
};
static_assert(sizeof(TSLHead_t) == 16, "TSLHead_t size");

class alignas(16) CTSListBase {
public:
    CTSListBase() {
        union {
            const void* p;
            size_t addr;
        } u;
        u.p = this;
        if ((u.addr & 0x0f) != 0) {
            UTL_ERROR(TIER0_PATH "tslist.h", 0x76, "CTSListBase::CTSListBase", "CTSListBase: Misaligned list\n");
        }
        _mm_storeu_si128(static_cast<__m128i*>(static_cast<void*>(&m_Head)), _mm_setzero_si128());
    }

    TSLNodeBase_t* Push(TSLNodeBase_t* pNode); // src: public/tier0/tslist.h (client.dll:0x2f65f0)

    TSLHead_t m_Head;
};
static_assert(sizeof(CTSListBase) == 16, "CTSListBase size");

// src: public/tier0/threadtools.h CInterlockedInt: assignment is an atomic exchange that returns the stored value
class CInterlockedInt {
public:
    CInterlockedInt(int nValue = 0) : m_nValue(nValue) {}
    int operator=(int nValue) {
        _InterlockedExchange(&m_nValue, nValue);
        return m_nValue;
    }
    // volatile: client.dll:0xaa4f92..0xaa4f95 xchg [this+0x20] then a re-read of the same field
    volatile long m_nValue;
};

extern void* FUN_8d90d0(size_t nBytes); // src: client.dll:0x8d90d0 (queue node allocator, called by the constructor)

template <class T, int nAlignment = 0>
class CTSQueue {
public:
    struct Node_t {
        Node_t* pNext;
        T elem;
    };

    CTSQueue();
    Node_t* Pop(); // src: public/tier0/tslist.h (client.dll:0x2d0370)
    bool PopItem(T* pResult) {
        Node_t* pNode = Pop();
        if (!pNode)
            return false;
        *pResult = pNode->elem;
        m_FreeNodes.Push(reinterpret_cast<TSLNodeBase_t*>(pNode));
        return true;
    }

    TSLHead_t m_Head;           // +0x00
    TSLHead_t m_Tail;           // +0x10
    CInterlockedInt m_nCount;   // +0x20
    CTSListBase m_FreeNodes;    // +0x30
    Node_t* End() { return (Node_t*)this; }
};

template <class T, int nAlignment>
CTSQueue<T, nAlignment>::CTSQueue() : m_nCount(0) {
    union {
        const void* p;
        size_t addr;
    } u;
    u.p = this;
    if ((u.addr & 0x0f) != 0) {
        UTL_ERROR(TIER0_PATH "tslist.h", 0x354, __FUNCTION__, "CTSQueue: Misaligned queue\n");
    }
    m_nCount = 0;
    m_Tail.m_nDepthSeq = 0;
    m_Head.m_nDepthSeq = 0;
    Node_t* pNode = (Node_t*)FUN_8d90d0(sizeof(Node_t));
    m_Tail.Next = (TSLNodeBase_t*)pNode;
    m_Head.Next = (TSLNodeBase_t*)pNode;
    pNode->pNext = End();
}
