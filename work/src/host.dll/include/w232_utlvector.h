#pragma once
// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h" / public/tier1/utlmemory.h (Source 2 tier1 layouts:
//      CUtlMemory {m_pMemory, m_nAllocationCount, m_nGrowSize with the 0xC0000000 external-buffer flags}, CUtlVector {m_Size, m_Memory}).
//      Destructor shape verified on host.dll .text$yd atexit destructors (e.g. host.dll:0x2cbfa0): RemoveAll() then
//      CUtlMemory::Purge() twice (CUtlVector::~CUtlVector -> Purge, then ~CUtlMemory -> Purge), Purge leaving m_nGrowSize alone.
#include <stddef.h>
#include <stdint.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/tier0_memalloc.h"

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    CUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    ~CUtlMemory() { Purge(); }

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    int NumAllocated() const { return m_nAllocationCount; }
    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    CUtlVector() : m_Size(0) {}
    ~CUtlVector() { Purge(); }

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory[i].~T();
        }
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    int m_Size;
    A m_Memory;
};
