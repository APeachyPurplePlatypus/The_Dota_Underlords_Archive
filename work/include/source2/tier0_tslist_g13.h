#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier0\tslist.h`
//      str `CTSListBase::CTSListBase`, `CTSListBase: Misaligned list\n` (server.dll:0x781c10, client.dll:0x2f66d0, 3 ch x2, 207 B x2);
//      reads frozen source2/tier1/utlmemory.h read-only.
// Canonical Source 2 tier0 CTSListBase header.

#include <stddef.h>
#include <stdint.h>
#if defined(TIER0_TSLIST_INLINE_CTOR) || defined(TIER0_TSLIST_INLINE_OPS)
#include <emmintrin.h>
#endif
#ifdef TIER0_TSLIST_INLINE_OPS
#include <intrin.h>
#include "source2/tier0_fastmutex.h"
#endif

#include "source2/tier1/utlmemory.h"

#define TIER0_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier0\\"

struct TSLNodeBase_t {
    TSLNodeBase_t* Next;
};

struct TSLHead_t {
    TSLNodeBase_t* Next;
    int64_t m_nDepthSeq;
};
static_assert(sizeof(TSLHead_t) == 16, "TSLHead_t size");

class CTSListBase {
public:
#ifdef TIER0_TSLIST_INLINE_CTOR
    // src: public/tier0/tslist.h (inline form expanded in client.dll:0xc14f70, 0xc15830, 0xc16db0)
    CTSListBase() {
        if (reinterpret_cast<size_t>(this) % 16 != 0) {
            UTL_ERROR(TIER0_PATH "tslist.h", 0x76, "CTSListBase::CTSListBase", "CTSListBase: Misaligned list\n");
        }
        _mm_storeu_si128(static_cast<__m128i*>(static_cast<void*>(&m_Head)), _mm_setzero_si128());
    }
#else
    CTSListBase(); // src: server.dll:0x781c10, client.dll:0x2f66d0 (3 ch, 207 B)
#endif

    // src: public/tier0/tslist.h (Source SDK 2013)
#ifdef TIER0_TSLIST_INLINE_OPS
    // src: public/tier0/tslist.h (inline lock-free push/pop expanded in client.dll:0xc12ab0, 0xc12c90, 0xc131e0)
    TSLNodeBase_t* Pop() {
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
            __m128i oldVal = _mm_load_si128(reinterpret_cast<const __m128i*>(&m_Head));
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

    TSLNodeBase_t* Push(TSLNodeBase_t* pNode) {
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
            oldHead.value64x2 = _mm_load_si128(reinterpret_cast<const __m128i*>(&m_Head));
            ThreadMemoryBarrier();
            TSLNodeBase_t* pOldNext = reinterpret_cast<TSLNodeBase_t*>(_mm_cvtsi128_si64(oldHead.value64x2));
            pNode->Next = pOldNext;
            __m128i hi = _mm_srli_si128(oldHead.value64x2, 8);
            ThreadMemoryBarrier();
            uint32_t ds = static_cast<uint32_t>(_mm_cvtsi128_si32(hi));
            ThreadMemoryBarrier();
            newHead.value.Next = pNode;
            newHead.value.HighZero = 0;
            newHead.value.DepthAndSequence = ds + 0x10001u;
            // volatile: parameter type of _InterlockedCompareExchange128
            if (_InterlockedCompareExchange128(reinterpret_cast<volatile int64_t*>(&m_Head), newHead.raw[1], newHead.raw[0], &oldHead.raw[0]) == 1) {
                return pOldNext;
            }
            _mm_pause();
        }
    }
#else
    TSLNodeBase_t* Push(TSLNodeBase_t* pNode); // src: server.dll:0x781b30, client.dll:0x2f65f0 (212 B; lock cmpxchg16b on the head)
    TSLNodeBase_t* Pop();
#endif
    TSLNodeBase_t* Detach();

    TSLHead_t m_Head;
};
static_assert(sizeof(CTSListBase) == 16, "CTSListBase size");
