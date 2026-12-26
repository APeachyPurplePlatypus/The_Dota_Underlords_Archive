#pragma once
#ifndef SOURCE2_TIER1_UTLVECTOR_H
#define SOURCE2_TIER1_UTLVECTOR_H
// LEGACY copy (2026-11-28, i6) of the pre-change shared tier1/utlvector.h: plain zero-init constructor, no destructors,
// Purge through UtlMemory_Free with the m_nGrowSize mask. Kept only for the recorded sources listed in
// work/notes/legacy-header-users.md; include it FIRST (before any header that includes tier1/utlvector.h) so that it
// takes the shared include guard. Do not use it in new code; convert users to ../utlvector.h.
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h`; RTTI CUtlVector<T,A>
#include "utlmemory.h" // tier1/legacy/utlmemory.h

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    typedef T ElemType_t;
    typedef A CAllocator;

    CUtlVector() : m_Size(0) {}
    CUtlVector(const CUtlVector& other) : m_Size(0) { CopyFrom(other); }
    void CopyFrom(const CUtlVector& other);

    int Count() const { return m_Size; }
    T& Element(int i) { return m_Memory[i]; }
    const T& Element(int i) const { return m_Memory[i]; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }
    T* Base() { return m_Memory.Base(); }
    const T* Base() const { return m_Memory.Base(); }
    int NumAllocated() const { return m_Memory.NumAllocated(); }
    T& Tail() { return Element(m_Size - 1); }

    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }
    void GrowVector(int num = 1);
    void ShiftElementsRight(int elem, int num = 1);
    void ShiftElementsLeft(int elem, int num = 1);

    int AddToTail();
    int AddToTail(const T& src);
    int InsertBefore(int elem);
    int InsertBefore(int elem, const T& src);
    int AddMultipleToTail(int num);
    int InsertMultipleBefore(int elem, int num);
    void CopyArray(const T* pArray, int size);
    void RemoveAll();
    void FastRemove(int elem);
    void Purge();

    int m_Size;
    A m_Memory;
};

template <class T, class A>
void CUtlVector<T, A>::GrowVector(int num) {
    int nNewSize = m_Size + num;
    if (nNewSize > m_Memory.NumAllocated()) {
        m_Memory.Grow(nNewSize - m_Memory.NumAllocated());
    }
    m_Size = nNewSize;
}

template <class T, class A>
void CUtlVector<T, A>::ShiftElementsRight(int elem, int num) {
    int numToMove = m_Size - elem - num;
    if ((numToMove > 0) && (num > 0))
        memmove(&Element(elem + num), &Element(elem), numToMove * sizeof(T));
}

template <class T, class A>
void CUtlVector<T, A>::ShiftElementsLeft(int elem, int num) {
    int numToMove = m_Size - elem - num;
    if ((numToMove > 0) && (num > 0))
        memmove(&Element(elem), &Element(elem + num), numToMove * sizeof(T));
}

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

template <class T, class A>
int CUtlVector<T, A>::AddToTail(const T& src) {
    int elem = m_Size;
    if (elem == m_Memory.NumAllocated()) {
        m_Memory.Grow(1);
    }
    ++m_Size;
    CopyConstruct(&m_Memory[elem], src);
    return elem;
}

template <class T, class A>
int CUtlVector<T, A>::InsertBefore(int elem) {
    GrowVector();
    ShiftElementsRight(elem);
    Construct(&Element(elem));
    return elem;
}

template <class T, class A>
int CUtlVector<T, A>::InsertBefore(int elem, const T& src) {
    GrowVector();
    ShiftElementsRight(elem);
    CopyConstruct(&Element(elem), src);
    return elem;
}

template <class T, class A>
int CUtlVector<T, A>::AddMultipleToTail(int num) { return InsertMultipleBefore(m_Size, num); }

template <class T, class A>
int CUtlVector<T, A>::InsertMultipleBefore(int elem, int num) {
    if (num == 0)
        return elem;
    GrowVector(num);
    ShiftElementsRight(elem, num);
    for (int i = 0; i < num; ++i)
        Construct(&Element(elem + i));
    return elem;
}

template <class T, class A>
void CUtlVector<T, A>::CopyArray(const T* pArray, int size) {
    m_Size = 0;
    if (size > 0) {
        GrowVector(size);
        for (int i = 0; i < size; i++)
            CopyConstruct(&Element(i), pArray[i]);
    }
}

template <class T, class A>
void CUtlVector<T, A>::RemoveAll() {
    for (int i = m_Size; --i >= 0;)
        Destruct(&Element(i));
    m_Size = 0;
}

template <class T, class A>
void CUtlVector<T, A>::Purge() {
    RemoveAll();
    m_Memory.Purge();
}

// src: public SDK CUtlVector::FastRemove; server.dll 0xb2b4a5 (CNetworkFieldScratchData method inlines it)
template <class T, class A>
void CUtlVector<T, A>::FastRemove(int elem) {
    Destruct(&Element(elem));
    if (m_Size > 0) {
        if (elem != m_Size - 1)
            memcpy(&Element(elem), &Element(m_Size - 1), sizeof(T));
        --m_Size;
    }
}

#endif // SOURCE2_TIER1_UTLVECTOR_H
