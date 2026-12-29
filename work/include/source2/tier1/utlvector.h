#pragma once
#ifndef SOURCE2_TIER1_UTLVECTOR_H // guard shared with tier1/legacy/utlvector.h (only one of the two may define the classes)
#define SOURCE2_TIER1_UTLVECTOR_H
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h`; RTTI CUtlVector<T,A>
#include "utlmemory.h"
// src: imp tier0.dll!V_qsort (server.dll IAT 0xc4caa8; C linkage: `_V_qsort` in the macOS build). The count is a
//      size_t: with an int the register copy of the count is scheduled after the comparator and width arguments.
extern "C" __declspec(dllimport) void V_qsort(void* pBase, size_t nNum, size_t nWidth, int (__cdecl* pfnCompare)(const void*, const void*));
// 2026-11-28 (i6): public SDK constructor CUtlVector(int growSize = 0, int initSize = 0), ~CUtlVector() { Purge(); },
// and the SDK element-removal / insertion / count members (Remove, FindAndRemove, RemoveMultiple, SetCount, ...).
// Existing bodies (AddToTail, GrowVector, InsertBefore, ...) are unchanged.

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
    // src: server.dll:0x773f52 (the copied vector of a CUtlMap node is compared with the new one before the copy)
    CUtlVector(const CUtlVector& other) : m_Size(0) { *this = other; }
    // src: public Source 2 SDK tier1/utlvector.h CUtlVector::Swap
    void Swap(CUtlVector& vec) {
        m_Memory.Swap(vec.m_Memory);
        V_swap(m_Size, vec.m_Size);
    }
    // guess: the SDK has no move constructor; a returned local vector is swapped with an empty one, whose pointer is then tested
    //        and freed: host.dll:0x1c5200, client.dll:0x6201f0, 0x10ec90, server.dll:0x2184d0, 0x2d1640, 0x32a8a0
    CUtlVector(CUtlVector&& moveFrom) noexcept : m_Size(0), m_Memory(0, 0) { Swap(moveFrom); }
    CUtlVector& operator=(const CUtlVector& other);
    // guess: the SDK has no move assignment; an assigned temporary exchanges its contents with the target after a self test:
    //        server.dll:0x2a3dec (target is a member: full exchange of grow size, pointer, allocation count, size), 0x0fcd6f, 0x25a8af
    CUtlVector& operator=(CUtlVector&& moveFrom) noexcept {
        if (this != &moveFrom)
            Swap(moveFrom);
        return *this;
    }
    ~CUtlVector() { Purge(); }
    void CopyFrom(const CUtlVector& other);

    int Count() const { return m_Size; }
    bool IsEmpty() const { return Count() == 0; } // public SDK; assert text "m_vecParentPlayerSlots.IsEmpty()" (server.dll:0x326010)
    // Range-for support (Source 2 tier1/utlvector.h has STL-style iterators; guess: exact form). Evidence: loops that
    // walk Base() .. Base() + Count() by pointer with a `!=` end test, e.g. CDACPlayerItemSlots::ClearAssignmentsForUnit
    // server.dll:0x32676c (elements) and 0x3267c8 (a vector returned by value).
    T* begin() { return Base(); }
    const T* begin() const { return Base(); }
    T* end() { return Base() + Count(); }
    const T* end() const { return Base() + Count(); }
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
    // src: public Source 2 SDK tier1/utlvector.h; client.dll:0x2d2930 is an instance, called by 0x2c7240 and 0x2c7270
    T* AddToTailGetPtr() { return &Element(AddToTail()); }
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
    template <class OtherA>
    int AddVectorToTail(const CUtlVector<T, OtherA>& src);
    void SetCount(int count);
    void SetSize(int size) { SetCount(size); }
    void SetCountNonDestructively(int count);
    void CopyArray(const T* pArray, int size);

    int Find(const T& src) const;
    bool HasElement(const T& src) const { return Find(src) >= 0; }
    void FillWithValue(const T& src);

    void FastRemove(int elem);
    void Remove(int elem);
    // src: public SDK tier1/utlvector.h CUtlVector::Sort (server.dll 0xcac11..0xcad57 inside SortUnitsVectorByFindRules:
    //      V_qsort when Base() is set, else the SDK's bubble-sort fallback)
    void Sort(int (__cdecl* compar)(const T*, const T*));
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

// src: the count call and the pointer test stand in AsyncCaption_t::LoadFromFile_Internal (server.dll:0x98e8a0, client.dll:0x8b9600) and in
//      CGameNetworkStringTables::Init (server.dll:0x75b690, client.dll:0x71b610). guess: CopyConstruct in the loop; only the first of the two
//      supports it, the public SDK assigns, and so does the private vector class of the second.
template <class T, class A>
void CUtlVector<T, A>::CopyArray(const T* pArray, int size) {
    SetCountNonDestructively(size);
    if (pArray) {
        for (int i = 0; i < size; i++)
            CopyConstruct(&Element(i), pArray[i]);
    }
}

// src: public SDK CUtlVector copy constructor body (count resized by its difference, element-wise copy), inlined
//      wherever game code copies the active-unit list into a local (server.dll 0x1c1660, 0x2535f0, 0x3356e0);
//      out-of-line copy for pointer elements server.dll:0x1f12c0.
template <class T, class A>
void CUtlVector<T, A>::CopyFrom(const CUtlVector& other) {
    int nCount = other.Count();
    SetCountNonDestructively(nCount);
    for (int i = 0; i < nCount; i++)
        (*this)[i] = other[i];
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

// src: public SDK CUtlVector::FastRemove; server.dll 0xb2b4a5 (CNetworkFieldScratchData method inlines it),
//      host.dll:0x1c5a70..0x1c72c0 (CDACBalanceCollection::MergeFrom), client.dll:0x30d5d0, server.dll:0x1f5560.
// inferred (owner-approved exception, AGENTS.md 2026-12-27): local size_t nBytes = sizeof(T) keeps memcpy as an OPCALL past
// MSVC 14.29 ivopt (matching the 32-bit Find() loop counter of ODL L0306) while allowing inline movups/mov for fixed-size T.
template <class T, class A>
void CUtlVector<T, A>::FastRemove(int elem) {
    Destruct(&Element(elem));
    if (m_Size > 0) {
        if (elem != m_Size - 1) {
            size_t nBytes = sizeof(T);
            memcpy(&Element(elem), &Element(m_Size - 1), nBytes);
        }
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
    if (nSrcCount != 0) {
        GrowVector(nSrcCount);
        for (int i = 0; i < nSrcCount; i++)
            CopyConstruct(&Element(base + i), src[i]);
    }
    return base;
}

template <class T, class A>
template <class OtherA>
int CUtlVector<T, A>::AddVectorToTail(const CUtlVector<T, OtherA>& src) {
    int base = Count();
    int nSrcCount = src.Count();
    if (nSrcCount != 0) {
        GrowVector(nSrcCount);
        for (int i = 0; i < nSrcCount; i++)
            CopyConstruct(&Element(base + i), src[i]);
    }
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

// src: public SDK tier1/utlvector.h CUtlVector::Sort; the SDK's C runtime qsort is tier0's V_qsort here
//      (server.dll 0xcac1d: `mov rcx,[r14+8]; test rcx,rcx; je <bubble sort>; mov edx,eax; lea r9,compar; mov r8d,8; call V_qsort`)
template <class T, class A>
void CUtlVector<T, A>::Sort(int (__cdecl* compar)(const T*, const T*)) {
    typedef int (__cdecl* QSortCompareFunc_t)(const void*, const void*);
    if (Count() <= 1)
        return;

    if (Base()) {
        V_qsort(Base(), Count(), sizeof(T), (QSortCompareFunc_t)(compar));
    } else {
        // this path is untested
        // if you want to sort vectors that use a non-sequential memory allocator,
        // you'll probably want to patch in a quicksort algorithm here
        // I just threw in this bubble sort to have something just in case...
        for (int i = m_Size - 1; i >= 0; --i) {
            for (int j = 1; j <= i; ++j) {
                if (compar(&Element(j - 1), &Element(j)) < 0) {
                    V_swap(Element(j - 1), Element(j));
                }
            }
        }
    }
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

// src: public SDK tier1/utlvector.h (in-place storage for MAX_SIZE elements, heap beyond that); sizes: gcsdk
//      CGCJob::m_vecLocks (<void*, 1> = 0x20), C_DAC_NPC attachment names (<CUtlString, 8> registered by
//      client.dll:0x308590 as the collection "CUtlVectorFixedGrowable")
template <class T, size_t MAX_SIZE>
class CUtlVectorFixedGrowable : public CUtlVector<T, CUtlMemoryFixedGrowable<T, MAX_SIZE> > {
    typedef CUtlVector<T, CUtlMemoryFixedGrowable<T, MAX_SIZE> > BaseClass;

public:
    CUtlVectorFixedGrowable(int growSize = 0) : BaseClass(growSize, MAX_SIZE) {}
    // guess: copied, never moved (not in the SDK, no shipped by-value use known): the elements can stand inside the object, so exchanging pointers would be wrong. Declaring the copies keeps the compiler from adding moves.
    CUtlVectorFixedGrowable(const CUtlVectorFixedGrowable&) = default;
    CUtlVectorFixedGrowable& operator=(const CUtlVectorFixedGrowable&) = default;
};
static_assert(sizeof(CUtlVectorFixedGrowable<void*, 1>) == 0x20, "CUtlVectorFixedGrowable<void*,1> size mismatch");
static_assert(sizeof(CUtlVectorFixedGrowable<void*, 2>) == 0x28, "CUtlVectorFixedGrowable<void*,2> size mismatch");

// src: public SDK tier1/utlvector.h (count + in-place storage for MAX_SIZE elements, never allocates)
template <class T, size_t MAX_SIZE>
class CUtlVectorFixed : public CUtlVector<T, CUtlMemoryFixed<T, MAX_SIZE> > {
    typedef CUtlVector<T, CUtlMemoryFixed<T, MAX_SIZE> > BaseClass;

public:
    CUtlVectorFixed(int growSize = 0, int initSize = 0) : BaseClass(growSize, initSize) {}
    CUtlVectorFixed(T* pMemory, int numElements) : BaseClass(pMemory, numElements) {}
    // guess: copied, never moved (not in the SDK, no shipped by-value use known): the elements stand inside the object. Declaring the copies keeps the compiler from adding moves.
    CUtlVectorFixed(const CUtlVectorFixed&) = default;
    CUtlVectorFixed& operator=(const CUtlVectorFixed&) = default;
};

#endif // SOURCE2_TIER1_UTLVECTOR_H
