#pragma once
// src: public SDK tier1/utlmemory.h CUtlMemoryConservative (heap block that grows to exactly the asked size and asks the
//      allocator for its capacity); server.dll:0x796c40, client.dll:0x778d10 (IMemAlloc::GetSize three times, then Realloc)
#include "utlvector.h"

template <class T>
class CUtlMemoryConservative {
public:
    CUtlMemoryConservative(int nGrowSize = 0, int nInitSize = 0) : m_pMemory(nullptr) { EnsureCapacity(nInitSize); }
    ~CUtlMemoryConservative() { Purge(); }

    T& operator[](int i) { return m_pMemory[i]; }
    const T& operator[](int i) const { return m_pMemory[i]; }
    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }

    int NumAllocated() const { return static_cast<int>(AllocSize() / sizeof(T)); }
    int Count() const { return NumAllocated(); }

    void Grow(int num = 1) {
        int nCurN = NumAllocated();
        ReAlloc((nCurN + num) * sizeof(T));
    }
    void EnsureCapacity(int num) {
        if (num > NumAllocated()) {
            ReAlloc(num * sizeof(T));
        }
    }
    void Purge() {
        g_pMemAlloc->Free(m_pMemory);
        m_pMemory = nullptr;
    }

private:
    size_t AllocSize() const { return m_pMemory ? g_pMemAlloc->GetSize(m_pMemory) : 0; }
    void ReAlloc(size_t nBytes) { m_pMemory = static_cast<T*>(g_pMemAlloc->Realloc(m_pMemory, nBytes)); }

    T* m_pMemory;
};
