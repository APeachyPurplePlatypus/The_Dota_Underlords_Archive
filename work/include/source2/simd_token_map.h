#pragma once
// Map from a 32-bit key to a value that compares 16 keys at a time with SSE2 (time-of-day and info_data key values).
// src: layout and code from CTimeOfDayStaticKeyValues (server.dll:0x3ba3a0 destructor, 0x3babb0..0x3bb7da lookups).
// guess: all names.

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// Index of the lowest set bit of a 4-bit mask, -1 for an empty mask.
extern const int g_nFirstSetBitOfNibble[16]; // src: server.dll:0x1134c00

template <class V, int SIZE = 16>
struct CSimdTokenBlock {
    __m128 m_Keys[SIZE / 4];
    V m_Values[SIZE];

    // Index of the key, or -1.
    int Find(__m128i keys) const {
        for (unsigned int i = 0; i < SIZE / 4; ++i) {
            int nMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(keys, _mm_castps_si128(m_Keys[i]))));
            if (nMask) {
                unsigned int nIndex = g_nFirstSetBitOfNibble[nMask] + i * 4;
                if (nIndex < SIZE) {
                    return nIndex;
                }
                break;
            }
        }
        return -1;
    }
    void Clear() {
        for (int i = 0; i < SIZE / 4; ++i) {
            m_Keys[i] = _mm_setzero_ps();
        }
    }
};

template <class V, int SIZE = 16>
class CSimdTokenMap {
public:
    struct Overflow_t {
        Overflow_t* m_pNext;
        CSimdTokenBlock<V, SIZE> m_Block; // +0x10
    };

    CSimdTokenMap() : m_pFallback(nullptr), m_pOverflow(nullptr) { m_Block.Clear(); }
    ~CSimdTokenMap() { RemoveAll(); }

    void RemoveAll() {
        while (m_pOverflow) {
            Overflow_t* pNext = m_pOverflow->m_pNext;
            delete m_pOverflow;
            m_pOverflow = pNext;
        }
        m_Block.Clear();
        m_pFallback = nullptr;
    }

    // Not yet verified: the lookups built on Find (server.dll:0x3babb0..0x3bb7da) differ in register choice only.
    // A key that is not in this map is looked up in the fallback map.
    bool Find(uint32_t nKey, const V** ppValue) const {
        __m128i keys = _mm_set1_epi32(nKey);
        const CSimdTokenMap* pMap = this;
        do {
            int nIndex = pMap->m_Block.Find(keys);
            if (nIndex != -1) {
                *ppValue = &pMap->m_Block.m_Values[nIndex];
                return true;
            }
            for (const Overflow_t* pOverflow = pMap->m_pOverflow; pOverflow; pOverflow = pOverflow->m_pNext) {
                nIndex = pOverflow->m_Block.Find(keys);
                if (nIndex != -1) {
                    *ppValue = &pOverflow->m_Block.m_Values[nIndex];
                    return true;
                }
            }
            pMap = pMap->m_pFallback;
        } while (pMap);
        return false;
    }

    // Replaces the value of the key or adds one. src: client.dll:0x201f40 (V = int, SIZE = 12), not written yet
    void Set(uint32_t nKey, V value);

    V Get(uint32_t nKey, V defaultValue) const {
        const V* pValue;
        if (Find(nKey, &pValue)) {
            return *pValue;
        }
        return defaultValue;
    }

    CSimdTokenBlock<V, SIZE> m_Block; // +0x00
    const CSimdTokenMap* m_pFallback; // behind the block
    Overflow_t* m_pOverflow;
};
static_assert(sizeof(CSimdTokenMap<float>) == 0x90, "CSimdTokenMap<float> size");
static_assert(sizeof(CSimdTokenMap<float>::Overflow_t) == 0x90, "CSimdTokenMap<float>::Overflow_t size");
static_assert(sizeof(CSimdTokenMap<int, 12>::Overflow_t) == 0x70, "CSimdTokenMap<int, 12>::Overflow_t size"); // client.dll:0x202108
