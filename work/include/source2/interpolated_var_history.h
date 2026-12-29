#pragma once
// The history of an interpolated variable: a ring of ticks with the values behind it.
// src: client.dll:0x8d100, 0x2590a0, 0x30ada0 (moved out of interpolated_var.h, which cannot stand beside client_entities.h)
// guess: names, unless noted
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier0_memalloc.h"

// Region-aware extension of IMemAlloc (slot 10 +0x50 = FreeRegion) without redefining IMemAlloc
class IMemAllocRegion : public IMemAlloc {
public:
    // slot 10 (+0x50) is IMemAlloc::RegionFree now that the shared interface declares all its slots (hs3 2026-11-29)
    void FreeRegion(uint8_t nRegion, void* pMem) { RegionFree(nRegion, pMem); }
};

struct InterpSampleEntry_t; // interpolated_var.h

// One history entry of the ring (8 bytes, client.dll:0x8d182 and 0x8d1d8); newest entry first.
struct InterpHistoryEntry_t {
    int32_t m_nTick;
    int16_t m_nSlot; // the value storage that the entry uses
};
static_assert(sizeof(InterpHistoryEntry_t) == 8, "InterpHistoryEntry_t size");

inline int FindFirstSetBit(uint32_t nBits) {
    if (!nBits)
        return -1;
    unsigned long nBit;
    if (!_BitScanForward(&nBit, nBits))
        return -1;
    return nBit;
}

inline void* MemAlloc_AllocAligned16(size_t nSize) {
    if (nSize == 0) {
        return nullptr;
    }
    uintptr_t pRaw = reinterpret_cast<uintptr_t>(g_pMemAlloc->RegionAlloc(0x36, nSize + 16 + sizeof(void*) - 1));
    uintptr_t pAligned = (pRaw + 16 + sizeof(void*) - 1) & ~static_cast<uintptr_t>(16 - 1);
    reinterpret_cast<uintptr_t*>(pAligned)[-1] = pRaw;
    return reinterpret_cast<void*>(pAligned);
}

inline void MemAlloc_FreeAligned(void* pMem) {
    if (pMem) {
        void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(pMem) & ~static_cast<uintptr_t>(7));
        g_pMemAlloc->RegionFree(0x37, pAligned[-1]);
    }
}

#define INTERP_MAX_INT(a, b) (((a) > (b)) ? (a) : (b))

template <typename T>
struct CHistoryRingBuffer {
    void* m_pData; // m_nCapacity entries, then m_nCapacity slots of m_nStride values
    uint32_t m_nHeadIdx : 6;
    uint32_t m_nStride : 6;
    uint32_t m_bPlainCopy : 1; // values are copied as bytes
    uint32_t m_nCount : 6;
    uint32_t m_nCapacity : 6;
    uint32_t m_nGrowSize : 6;
    uint32_t m_bUnknown31 : 1;
    uint32_t m_nFreeSlots; // bit mask of the free value slots: Clear sets every bit, client.dll:0x8d1dd sets those of dropped entries
    int32_t m_nLastChangedTick; // +0x10 client.dll:0x258f90 guess: name
    int32_t m_nGapTicks; // a longer gap between two entries gets entries of its own (client.dll:0x258870)
    float m_flInterpolationAmount; // +0x18 client.dll:0x2576f7
    uint32_t m_nUnknown1C;

    int Count() const { return m_nCount; }
    InterpHistoryEntry_t* Entries() const { return static_cast<InterpHistoryEntry_t*>(m_pData); }
    void GetEntry(int nIndex, InterpSampleEntry_t* pEntry) const; // guess: name

    void Clear() {
        m_nHeadIdx = 0;
        m_nCount = 0;
        m_nFreeSlots = 0xffffffff;
    }

    // The ring helpers below are expanded in client.dll:0x8d100, 0x258870 and 0x258b70
    size_t WrapIndex(int nPosition) const {
        if (nPosition >= static_cast<int>(m_nCapacity))
            nPosition -= m_nCapacity;
        return nPosition;
    }

    InterpHistoryEntry_t& Entry(int nIndex) const { return Entries()[WrapIndex(m_nHeadIdx + nIndex)]; }

    T* SlotValues(int nSlot) const { return reinterpret_cast<T*>(Entries() + m_nCapacity) + nSlot * m_nStride; }
    T* Values(int nIndex) const { return SlotValues(Entry(nIndex).m_nSlot); }

    // Out of line for the values of CIKInterpolationState (client.dll:0x77f7f0), expanded elsewhere
    void CopyValues(T* pDest, const T* pSource) {
        if (m_bPlainCopy) {
            memcpy(pDest, pSource, m_nStride * sizeof(T));
        } else {
            for (int i = 0; i < static_cast<int>(m_nStride); ++i)
                pDest[i] = pSource[i];
        }
    }

    void Set(int nIndex, int nTick, const T* pValues) {
        size_t nPosition = WrapIndex(m_nHeadIdx + nIndex);
        Entries()[nPosition].m_nTick = nTick;
        CopyValues(SlotValues(Entries()[nPosition].m_nSlot), pValues);
    }

    void Truncate(int nNewCount) {
        if (nNewCount < static_cast<int>(m_nCount)) {
            for (int i = nNewCount; i < static_cast<int>(m_nCount); ++i)
                m_nFreeSlots |= 1 << Entry(i).m_nSlot;
            m_nCount = nNewCount;
        }
    }

    // Returns the index of the new entry: public SDK CSimpleRingBuffer::AddToHead
    int AddToHead() {
        EnsureCapacity(m_nCount + 1);
        ++m_nCount;
        if (m_nHeadIdx == 0)
            m_nHeadIdx = m_nCapacity;
        --m_nHeadIdx;
        int nSlot = FindFirstSetBit(m_nFreeSlots);
        m_nFreeSlots &= ~(1 << nSlot);
        Entries()[m_nHeadIdx].m_nSlot = nSlot;
        return 0;
    }

    void RemoveHead() {
        if (m_nCount > 0) {
            m_nFreeSlots |= 1 << Entries()[m_nHeadIdx].m_nSlot;
            ++m_nHeadIdx;
            if (m_nHeadIdx >= m_nCapacity)
                m_nHeadIdx -= m_nCapacity;
            --m_nCount;
        }
    }

    // A new entry in front of the one at nIndex
    void InsertBefore(int nIndex) {
        AddToHead();
        for (int i = 0; i < nIndex; ++i) {
            InterpHistoryEntry_t& next = Entry(i + 1);
            InterpHistoryEntry_t& entry = Entry(i);
            int32_t nTick = entry.m_nTick;
            int16_t nSlot = entry.m_nSlot;
            entry.m_nTick = next.m_nTick;
            entry.m_nSlot = next.m_nSlot;
            next.m_nTick = nTick;
            next.m_nSlot = nSlot;
        }
    }

    void EnsureCapacity(int nMinCapacity); // client.dll:0x30ada0, 0x60e1e0, 0x2586c0, 0x79d850, 0x724380

    CHistoryRingBuffer() { // expanded in client.dll:0x779c20
        m_pData = nullptr;
        m_nHeadIdx = 0;
        m_nStride = 1;
        m_bPlainCopy = true;
        m_nCount = 0;
        m_nCapacity = 0;
        m_nGrowSize = 8;
        m_nFreeSlots = 0xffffffff;
        m_nGapTicks = 0;
        m_flInterpolationAmount = 0;
        m_nLastChangedTick = 0;
    }
    template <typename U>
    auto DestroyValues(int) -> decltype(static_cast<void>(sizeof(U))) {
        uint32_t nValues = m_nCapacity * m_nStride;
        U* pValue = reinterpret_cast<U*>(Entries() + m_nCapacity);
        for (uint32_t i = 0; i != nValues; ++i) {
            pValue->~U();
            ++pValue;
        }
    }

    template <typename U>
    void DestroyValues(...) {}

    // The shipped destructor ends the values too, as Purge does. For forward-declared T (twelve existing sources),
    // DestroyValues<T> falls back to the empty overload while complete T runs the element destructor loop.
    ~CHistoryRingBuffer();

    // Gives the entries to another ring and leaves this one empty. guess: name; src: client.dll:0x77ff10
    void MoveTo(CHistoryRingBuffer& other);

    // Ends the values and gives the memory back. guess: name; src: expanded in client.dll:0x77f270, 0x77f150 and 0x77ff10
    // forceinline: approved exception (AGENTS.md 2026-12-27): expanded in client.dll:0x77f270, 0x77f150 and 0x77ff10
    __forceinline void Purge() {
        DestroyValues<T>(0);
        m_nCapacity = 0;
        MemAlloc_FreeAligned(m_pData);
        m_pData = nullptr;
        Clear();
    }

    // The number of values of one entry; another number empties the ring. guess: name
    void SetStride(int nStride); // src: client.dll:0x77f150
};
static_assert(sizeof(CHistoryRingBuffer<int>) == 0x20, "CHistoryRingBuffer size");

template <typename T>
CHistoryRingBuffer<T>::~CHistoryRingBuffer() {
    Purge();
}

template <typename T>
void CHistoryRingBuffer<T>::MoveTo(CHistoryRingBuffer<T>& other) {
    other.Purge();
    other.m_pData = m_pData;
    other.m_nHeadIdx = m_nHeadIdx;
    other.m_nStride = m_nStride;
    other.m_bPlainCopy = m_bPlainCopy;
    other.m_nCount = m_nCount;
    other.m_nCapacity = m_nCapacity;
    other.m_nGrowSize = m_nGrowSize;
    other.m_nFreeSlots = m_nFreeSlots;
    m_pData = nullptr;
    m_nCapacity = 0;
    Clear();
}

template <typename T>
void CHistoryRingBuffer<T>::SetStride(int nStride) {
    nStride = INTERP_MAX_INT(1, nStride);
    if (nStride == static_cast<int>(m_nStride))
        return;
    Purge();
    m_nStride = nStride;
}

template <typename T>
void CHistoryRingBuffer<T>::EnsureCapacity(int nMinCapacity) {
    if (nMinCapacity <= static_cast<int>(m_nCapacity) || m_nCapacity >= 32) {
        return;
    }
    uint32_t nGrow = m_nGrowSize;
    int nNewCap = static_cast<int>(((static_cast<uint32_t>(nMinCapacity) + nGrow - 1) / nGrow) * nGrow);
    if (nNewCap > 32) {
        nNewCap = 32;
    }
    size_t nAllocSize = static_cast<size_t>(nNewCap) * (sizeof(InterpHistoryEntry_t) + static_cast<size_t>(m_nStride) * sizeof(T));
    void* pNewData = MemAlloc_AllocAligned16(nAllocSize);
    size_t nHeaderBytes = static_cast<size_t>(nNewCap) * sizeof(InterpHistoryEntry_t);
    memset(pNewData, 0, nHeaderBytes);
    InterpHistoryEntry_t* pNewHeaders = static_cast<InterpHistoryEntry_t*>(pNewData);
    T* pNewValues = reinterpret_cast<T*>(pNewHeaders + nNewCap);
    uint32_t nNewTotal = static_cast<uint32_t>(nNewCap) * m_nStride;
    for (int i = 0; i < static_cast<int>(nNewTotal); ++i) {
        new (&pNewValues[i]) T;
    }

    if (m_pData != nullptr) {
        for (uint32_t i = 0; static_cast<int>(i) < static_cast<int>(m_nCount); ++i) {
            int nRingIdx = WrapIndex(static_cast<int>(m_nHeadIdx) + static_cast<int>(i));
            pNewHeaders[static_cast<int>(i)] = Entries()[nRingIdx];
        }
        m_nHeadIdx = 0;
        uint32_t nTotalElems = m_nCapacity * m_nStride;
        T* pSrc = reinterpret_cast<T*>(Entries() + m_nCapacity);
        for (uint32_t i = 0; i != nTotalElems; ++i) {
            if (m_bPlainCopy) {
                memcpy(pNewValues, pSrc, sizeof(T));
            } else {
                *pNewValues = *pSrc;
            }
            pSrc->~T();
            ++pNewValues;
            ++pSrc;
        }
    }

    m_nCapacity = nNewCap;
    MemAlloc_FreeAligned(m_pData);
    m_pData = pNewData;
}

