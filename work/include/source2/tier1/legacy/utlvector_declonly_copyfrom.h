#pragma once
// LEGACY COPY (hs1, 2026-11-29) of tier1/utlvector.h as it was before the CopyFrom body landed: CopyFrom is declared
// only, so the copy constructor calls it out of line. Kept for the sources listed in work/notes/legacy-header-users.md
// (CUtlMap NewNode instantiations whose shipped code calls CopyFrom: server.dll:0x1fdf2d -> 0x1f12c0).
// Include it BEFORE anything that includes tier1/utlvector.h (shared guard).
#ifndef SOURCE2_TIER1_UTLVECTOR_H // guard shared with tier1/legacy/utlvector.h (only one of the two may define the classes)
#define SOURCE2_TIER1_UTLVECTOR_H
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h`; RTTI CUtlVector<T,A>
#include "../utlmemory.h"
// 2026-11-28 (i6): public SDK constructor CUtlVector(int growSize = 0, int initSize = 0), ~CUtlVector() { Purge(); },
// and the SDK element-removal / insertion / count members (Remove, FindAndRemove, RemoveMultiple, SetCount, ...).
// Existing bodies (AddToTail, GrowVector, InsertBefore, CopyArray, ...) are unchanged.

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    typedef T ElemType_t;
    typedef A CAllocator;

    // src: public SDK CUtlVector(int growSize, int initSize) / ~CUtlVector(); client.dll 0xc70750 (atexit destructor of a
    //      CUtlVector global: RemoveAll, CUtlMemory::Purge, then ~CUtlMemory's Purge)
    CUtlVector(int growSize = 0, int initSize = 0) : m_Size(0), m_Memory(growSize, initSize) {}
    CUtlVector(T* pMemory, int allocationCount, int numElements = 0)
        : m_Size(numElements), m_Memory(pMemory, allocationCount) {}
    CUtlVector(const CUtlVector& other) : m_Size(0) { CopyFrom(other); }
    CUtlVector& operator=(const CUtlVector& other);
    ~CUtlVector() { Purge(); }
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
    const T& Tail() const { return Element(m_Size - 1); }
    T& Head() { return Element(0); }
    const T& Head() const { return Element(0); }

    bool IsValidIndex(int i) const { return (i >= 0) && (i < m_Size); }
    static int InvalidIndex() { return -1; }

    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }
    void EnsureCount(int num);
    void GrowVector(int num = 1);
    void ShiftElementsRight(int elem, int num = 1);
    void ShiftElementsLeft(int elem, int num = 1);

    int AddToHead();
    int AddToTail();
    int InsertAfter(int elem);
    int AddToHead(const T& src);
    int AddToTail(const T& src);
    int InsertAfter(int elem, const T& src);
    int InsertBefore(int elem);
    int InsertBefore(int elem, const T& src);
    int AddMultipleToHead(int num);
    int AddMultipleToTail(int num);
    int AddMultipleToTail(int num, const T* pToCopy);
    int InsertMultipleBefore(int elem, int num);
    int InsertMultipleBefore(int elem, int num, const T* pToInsert);
    int InsertMultipleAfter(int elem, int num);
    int AddVectorToTail(const CUtlVector& src);
    void SetCount(int count);
    void SetSize(int size) { SetCount(size); }
    void SetCountNonDestructively(int count);
    void CopyArray(const T* pArray, int size);

    int Find(const T& src) const;
    bool HasElement(const T& src) const { return Find(src) >= 0; }
    void FillWithValue(const T& src);

    void FastRemove(int elem);
    void Remove(int elem);
    bool FindAndRemove(const T& src);
    bool FindAndFastRemove(const T& src);
    void RemoveMultiple(int elem, int num);
    void RemoveMultipleFromHead(int num);
    void RemoveMultipleFromTail(int num);
    void RemoveAll();
    void Purge();
    void PurgeAndDeleteElements();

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

// src: public SDK CUtlVector::operator= in its Source 2 form (self-assignment test, count resized by its
//      difference, element-wise copy): out-of-line copy server.dll 0x44db50 (CUtlVector<uint64>), inlined at
//      server.dll 0xcb402 (FindUnitsInCellRange copying the active-unit list) and 0xcb535. The resize is the
//      delta form this header calls SetCountNonDestructively (server.dll 0x44dbc0 is its out-of-line copy).
template <class T, class A>
inline CUtlVector<T, A>& CUtlVector<T, A>::operator=(const CUtlVector<T, A>& other) {
    if (&other == this)
        return *this;
    int nCount = other.Count();
    SetCountNonDestructively(nCount);
    for (int i = 0; i < nCount; i++)
        (*this)[i] = other[i];
    return *this;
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

// ---- public SDK members added 2026-11-28 (i6); bodies as in the public tier1/utlvector.h ----
template <class T, class A>
void CUtlVector<T, A>::EnsureCount(int num) {
    if (Count() < num)
        AddMultipleToTail(num - Count());
}

template <class T, class A>
inline int CUtlVector<T, A>::AddToHead() { return InsertBefore(0); }

template <class T, class A>
inline int CUtlVector<T, A>::InsertAfter(int elem) { return InsertBefore(elem + 1); }

template <class T, class A>
inline int CUtlVector<T, A>::AddToHead(const T& src) { return InsertBefore(0, src); }

template <class T, class A>
inline int CUtlVector<T, A>::InsertAfter(int elem, const T& src) { return InsertBefore(elem + 1, src); }

template <class T, class A>
inline int CUtlVector<T, A>::AddMultipleToHead(int num) { return InsertMultipleBefore(0, num); }

template <class T, class A>
inline int CUtlVector<T, A>::AddMultipleToTail(int num, const T* pToCopy) {
    return InsertMultipleBefore(m_Size, num, pToCopy);
}

template <class T, class A>
int CUtlVector<T, A>::InsertMultipleBefore(int elem, int num, const T* pToInsert) {
    if (num == 0)
        return elem;
    GrowVector(num);
    ShiftElementsRight(elem, num);
    if (!pToInsert) {
        for (int i = 0; i < num; ++i)
            Construct(&Element(elem + i));
    } else {
        for (int i = 0; i < num; i++)
            CopyConstruct(&Element(elem + i), pToInsert[i]);
    }
    return elem;
}

template <class T, class A>
int CUtlVector<T, A>::InsertMultipleAfter(int elem, int num) { return InsertMultipleBefore(elem + 1, num); }

template <class T, class A>
int CUtlVector<T, A>::AddVectorToTail(const CUtlVector& src) {
    int base = Count();
    int nSrcCount = src.Count();
    EnsureCapacity(base + nSrcCount);
    m_Size += nSrcCount;
    for (int i = 0; i < nSrcCount; i++)
        CopyConstruct(&Element(base + i), src[i]);
    return base;
}

template <class T, class A>
void CUtlVector<T, A>::SetCount(int count) {
    RemoveAll();
    AddMultipleToTail(count);
}

template <class T, class A>
void CUtlVector<T, A>::SetCountNonDestructively(int count) {
    int delta = count - m_Size;
    if (delta > 0)
        AddMultipleToTail(delta);
    else if (delta < 0)
        RemoveMultipleFromTail(-delta);
}

template <class T, class A>
int CUtlVector<T, A>::Find(const T& src) const {
    for (int i = 0; i < Count(); ++i) {
        if (Element(i) == src)
            return i;
    }
    return -1;
}

template <class T, class A>
void CUtlVector<T, A>::FillWithValue(const T& src) {
    for (int i = 0; i < Count(); i++)
        Element(i) = src;
}

template <class T, class A>
void CUtlVector<T, A>::Remove(int elem) {
    Destruct(&Element(elem));
    ShiftElementsLeft(elem);
    --m_Size;
}

template <class T, class A>
bool CUtlVector<T, A>::FindAndRemove(const T& src) {
    int elem = Find(src);
    if (elem != -1) {
        Remove(elem);
        return true;
    }
    return false;
}

template <class T, class A>
bool CUtlVector<T, A>::FindAndFastRemove(const T& src) {
    int elem = Find(src);
    if (elem != -1) {
        FastRemove(elem);
        return true;
    }
    return false;
}

template <class T, class A>
void CUtlVector<T, A>::RemoveMultiple(int elem, int num) {
    for (int i = elem + num; --i >= elem;)
        Destruct(&Element(i));
    ShiftElementsLeft(elem, num);
    m_Size -= num;
}

template <class T, class A>
void CUtlVector<T, A>::RemoveMultipleFromHead(int num) {
    for (int i = num; --i >= 0;)
        Destruct(&Element(i));
    ShiftElementsLeft(0, num);
    m_Size -= num;
}

template <class T, class A>
void CUtlVector<T, A>::RemoveMultipleFromTail(int num) {
    for (int i = m_Size - num; i < m_Size; i++)
        Destruct(&Element(i));
    m_Size -= num;
}

template <class T, class A>
void CUtlVector<T, A>::PurgeAndDeleteElements() {
    for (int i = 0; i < m_Size; i++)
        delete Element(i);
    Purge();
}

// src: public SDK tier1/utlvector.h (vector of heap objects that deletes its elements when it goes away);
//      server.dll 0x1dd770 / client.dll 0x6a8aa0 (out-of-line destructor of one instantiation)
template <class T>
class CUtlVectorAutoPurge : public CUtlVector<T, CUtlMemory<T, int> > {
public:
    ~CUtlVectorAutoPurge() { this->PurgeAndDeleteElements(); }
};

#endif // SOURCE2_TIER1_UTLVECTOR_H
