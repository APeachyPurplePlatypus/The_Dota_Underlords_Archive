#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier0\tslist.h` ("CTSListBase::CTSListBase" line 0x76,
//      "CTSQueue<class google::protobuf::Message *,0>::CTSQueue" line 0x354); public/tier0/threadtools.h CInterlockedIntT.
// Header-inline tier0 constructors, for translation units where the shipped code inlines both CTSListBase::CTSListBase
// and CTSQueue::CTSQueue into the caller (server.dll:0xb52760). Do not include together with source2/tier0_tslist_g13.h.
#include <stddef.h>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include "../../../include/source2/tier0_threadtools.h" // CInterlockedIntT
#include "../../../include/source2/tier1/utlmemory.h"

#define W203_TIER0_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier0\\"

typedef CInterlockedIntT<int> CInterlockedInt;
typedef CInterlockedIntT<unsigned int> CInterlockedUInt;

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
        if (((size_t)&m_Head) % 16 != 0) {
            UTL_ERROR(W203_TIER0_PATH "tslist.h", 0x76, "CTSListBase::CTSListBase", "CTSListBase: Misaligned list\n");
        }
        // head (Next + depth/sequence) cleared as one 128-bit value, as the shipped movdqu store shows
        _mm_storeu_si128((__m128i*)&m_Head, _mm_setzero_si128());
    }

    TSLHead_t m_Head;
};
static_assert(sizeof(CTSListBase) == 16, "CTSListBase size");

template <class T, int nAlignment = 0>
class CTSQueue {
public:
    struct Node_t {
        Node_t* pNext;
        T elem;
    };

    CTSQueue() {
        if (((size_t)&m_Head) % 16 != 0) {
            UTL_ERROR(W203_TIER0_PATH "tslist.h", 0x354, __FUNCTION__, "CTSQueue: Misaligned queue\n");
        }
        m_Count = 0;
        m_Head.m_nDepthSeq = m_Tail.m_nDepthSeq = 0;
        m_Head.Next = m_Tail.Next = (TSLNodeBase_t*)new Node_t; // the list always contains a dummy node
        ((Node_t*)m_Head.Next)->pNext = End();
    }

    Node_t* End() { return (Node_t*)this; }
    bool PopItem(T* pResult);     // server.dll:0xb53870
    void PushItem(const T& init); // server.dll:0xb53b70
    int Count() const { return m_Count; }

    TSLHead_t m_Head;           // +0x00
    TSLHead_t m_Tail;           // +0x10
    CInterlockedInt m_Count;    // +0x20
    CTSListBase m_FreeNodes;    // +0x30
};
