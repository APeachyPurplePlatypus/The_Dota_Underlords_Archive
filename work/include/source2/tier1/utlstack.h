#pragma once
// src: public SDK tier1/utlstack.h (class CUtlStack<T, M>), the members used so far.
// Evidence: CUtlOctree::Unserialize (server.dll:0xbf79e0) grows its local stack on `m_Size >= NumAllocated()`
//           (GrowStack), where CUtlVector::AddToTail tests for equality. The stack of render views stores m_pElements (+0x18)
//           after each growth (server.dll:0x412088) and between the two purges of its destructor (server.dll:0x411f93).

#include "utlmemory.h"

template <class T, class M = CUtlMemory<T> >
class CUtlStack {
public:
    CUtlStack(int growSize = 0, int initSize = 0) : m_Memory(growSize, initSize), m_Size(0) { ResetDbgInfo(); }
    ~CUtlStack() { Purge(); }

    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
    T& Element(int i) { return m_Memory.m_pMemory[i]; }
    int Count() const { return m_Size; }

    // src: public SDK; server.dll:0x411fd0 (0x402340 uses the returned index)
    int Push() {
        GrowStack();
        ::new (&Element(m_Size - 1)) T;
        return m_Size - 1;
    }
    void Push(const T& src) {
        GrowStack();
        ::new (&Element(m_Size - 1)) T(src);
    }
    void Pop() {
        Element(m_Size - 1).~T();
        --m_Size;
    }
    void Pop(T& oldTop) {
        oldTop = Top();
        Pop();
    }
    T& Top() { return Element(m_Size - 1); }

    void Clear() {
        for (int i = m_Size; --i >= 0;) {
            Element(i).~T();
        }
        m_Size = 0;
    }
    void Purge() {
        Clear();
        m_Memory.Purge();
        ResetDbgInfo();
    }

private:
    void GrowStack() {
        if (m_Size >= m_Memory.m_nAllocationCount) {
            m_Memory.Grow();
        }
        ++m_Size;
        ResetDbgInfo();
    }
    void ResetDbgInfo() { m_pElements = m_Memory.m_pMemory; }

    M m_Memory;
    int m_Size;
    T* m_pElements; // for easier access to the elements in the debugger
};
