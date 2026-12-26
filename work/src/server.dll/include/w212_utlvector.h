#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlmemory.h` / `utlvector.h` (Source 2 tier1).
// Trimmed copy of work/include/source2/tier1/utlmemory.h + utlvector.h (frozen shared headers) with the
// public SDK constructors: CUtlMemory(int nGrowSize = 0, int nInitAllocationCount = 0) allocates when the
// initial count is non-zero, CUtlVector(int growSize = 0, int initSize = 0) forwards both.
// Evidence: the VScript class-description builders (server.dll 0x441020, 0x87e5a0, 0x3e9bc0, 0x81f800) zero
// m_Size, then the preceding member, then the memory block; the shared header's plain zero-init ctor gives
// declaration order instead. Grow() / AddToTail() bodies are unchanged from the shared header.
// Do not include together with ../../../include/source2/tier1/utlmemory.h (same class names).
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "../../../include/source2/tier0_memalloc.h"

template <class T> inline T* Construct(T* pMemory) { return ::new (pMemory) T; }

// allocator thunks (g_pMemAlloc based in the shipped binaries)
int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMem, bool bRealloc, int64_t nNewBytes, int64_t nOldBytes);

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    CUtlMemory(int nGrowSize = 0, int nInitAllocationCount = 0)
        : m_pMemory(nullptr), m_nAllocationCount(nInitAllocationCount), m_nGrowSize(nGrowSize) {
        if (m_nAllocationCount) {
            m_pMemory = (T*)g_pMemAlloc->Alloc(m_nAllocationCount * sizeof(T));
        }
    }

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    T* Base() { return m_pMemory; }
    int NumAllocated() const { return m_nAllocationCount; }
    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    inline void Grow(int num = 1);

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T, class I>
inline void CUtlMemory<T, I>::Grow(int num) {
    if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
        return;
    int nAllocationRequested = m_nAllocationCount + num;
    int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
        m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));

    // If the index type can't hold the new count, back off (binary search) toward the request
    if ((int)(I)nNewAllocationCount < nAllocationRequested) {
        if ((int)(I)nNewAllocationCount == 0 && (int)(I)(nNewAllocationCount - 1) >= nAllocationRequested) {
            --nNewAllocationCount;
        } else {
            if ((int)(I)nAllocationRequested != nAllocationRequested) {
                return;
            }
            while ((int)(I)nNewAllocationCount < nAllocationRequested) {
                nNewAllocationCount = (nAllocationRequested + nNewAllocationCount) / 2;
            }
        }
    }

    m_pMemory = (T*)UtlMemory_Realloc(
        m_pMemory, (m_nGrowSize & EXTERNAL_FLAGS) == 0,
        (int64_t)nNewAllocationCount * sizeof(T), (int64_t)m_nAllocationCount * sizeof(T));
    if (m_nGrowSize & EXTERNAL_FLAGS) {
        m_nGrowSize &= GROW_MASK;
    }
    m_nAllocationCount = nNewAllocationCount;
}

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    CUtlVector(int growSize = 0, int initSize = 0) : m_Size(0), m_Memory(growSize, initSize) {}

    int Count() const { return m_Size; }
    T& Element(int i) { return m_Memory[i]; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }

    int AddToTail();

    int m_Size;
    A m_Memory;
};

template <class T, class A>
int CUtlVector<T, A>::AddToTail() {
    int elem = m_Size;
    if (elem == m_Memory.NumAllocated()) {
        m_Memory.Grow(1);
    }
    ++m_Size;
    Construct(&m_Memory[elem]);
    return elem;
}
