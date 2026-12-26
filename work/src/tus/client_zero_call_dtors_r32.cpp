// src: guess - zero-call container destructors (CUtlRBTree, nested CUtlVector bucket pool, indexed intrusive list)
// client.dll:0x634300 (400 B), 0x6abb30 (400 B), 0x6adc40 (221 B), 0x6ad870 (218 B),
//            0x6ada80 (218 B), 0x6adb60 (218 B), 0x6cbb50 (283 B), 0x883910 (377 B)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

namespace r32_dtors {

template <class T, class I = int>
struct UtlMem {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~UtlMem() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    int NumAllocated() const { return m_nAllocationCount; }
    T* Base() { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    bool IsIdxValid(I i) const { return i >= 0 && i < m_nAllocationCount; }
    I First() const { return (m_nAllocationCount > 0) ? (I)0 : (I)-1; }
    I Next(I i) const {
        I next = (I)(i + 1);
        return IsIdxValid(next) ? next : (I)-1;
    }
    bool IsValidIterator(I i) const { return i != (I)-1; }
    static I InvalidIterator() { return (I)-1; }
};

template <class T>
struct UtlVec {
    int m_Size;         // +0x00
    UtlMem<T> m_Memory; // +0x08

    ~UtlVec() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory[i]; }
    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec<void*>) == 0x18, "UtlVec");

// ---------------------------------------------------------------------------
// 0x634300 (elem size 0x18) & 0x6abb30 (elem size 0x10)
// Nested CUtlVector<CUtlVector<TElem>> pool with (bucket << 16) | slot handle
// ---------------------------------------------------------------------------
template <class TElem>
struct BucketPoolBase {
    ~BucketPoolBase(); // src: client.dll:0x08e930

    int m_Size;                      // +0x00
    UtlMem<UtlVec<TElem>> m_Buckets; // +0x08
    uint64_t m_nReserved18;          // +0x18
};
static_assert(sizeof(BucketPoolBase<void*>) == 0x20, "BucketPoolBase");

template <class TElem>
struct BucketPoolDtor : public BucketPoolBase<TElem> {
    int m_nActiveCount; // +0x20

    uint32_t FirstHandle() const {
        intptr_t n = this->m_Size;
        for (intptr_t b = 0; b < n; ++b) {
            if (this->m_Buckets[static_cast<int>(b)].Count() > 0) {
                return static_cast<uint32_t>(b) << 16;
            }
        }
        return 0xFFFFFFFFu;
    }

    uint32_t NextHandle(uint32_t h) const {
        uint32_t next = h + 1;
        uint32_t b = next >> 16;
        uint32_t s = next & 0xFFFFu;
        intptr_t n = this->m_Size;
        for (intptr_t bi = b; bi < n; ++bi, s = 0) {
            if (static_cast<int>(s) < this->m_Buckets[static_cast<int>(bi)].Count()) {
                return (static_cast<uint32_t>(bi) << 16) | s;
            }
        }
        return 0xFFFFFFFFu;
    }

    void PurgeAllBuckets() {
        intptr_t n = this->m_Size;
        for (intptr_t b = 0; b < n; ++b) {
            this->m_Buckets[static_cast<int>(b)].Purge();
        }
    }

    ~BucketPoolDtor() {
        for (uint32_t h = FirstHandle(); h != 0xFFFFFFFFu; h = NextHandle(h)) {
            uint32_t b = h >> 16;
            uint32_t s = h & 0xFFFFu;
            g_pMemAlloc->Free(this->m_Buckets[static_cast<int>(b)][static_cast<int>(s)].m_pSelf);
        }
        PurgeAllBuckets();
        m_nActiveCount = 0;
        PurgeAllBuckets();
    }
};

struct Elem24 {
    void* m_pSelf;
    uint64_t m_nField08;
    uint64_t m_nField10;
};
static_assert(sizeof(Elem24) == 0x18, "Elem24");

struct Elem16 {
    void* m_pSelf;
    uint64_t m_nField08;
};
static_assert(sizeof(Elem16) == 0x10, "Elem16");

template struct BucketPoolDtor<Elem24>; // client.dll:0x634300
template struct BucketPoolDtor<Elem16>; // client.dll:0x6abb30

// ---------------------------------------------------------------------------
// 0x6adc40 (0x40), 0x6ad870 (0x1c), 0x6ada80 (0x58), 0x6adb60 (0x38)
// CUtlRBTree<T, int> destructor
// ---------------------------------------------------------------------------
template <class I>
struct RBLinks {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct RBNode : public RBLinks<I> {
    T m_Data;
};

template <class T, class LessFunc_t>
struct RBTreeDtorInt {
    LessFunc_t m_LessFunc; // +0x00
    UtlMem<RBNode<T, int>, int> m_Elements;
    int m_Root;
    int m_NumElements;
    int m_FirstFree;
    int m_LastAlloc;

    bool IsValidIndex(int i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (i > m_LastAlloc)
            return false;
        return m_Elements[i].m_Left != i;
    }

    void RemoveAll() {
        if (m_LastAlloc == -1)
            return;
        for (int it = 0; it >= 0 && it < m_Elements.NumAllocated(); ++it) {
            if (IsValidIndex(it)) {
                m_Elements[it].m_Right = m_FirstFree;
                m_Elements[it].m_Left = it;
                m_FirstFree = it;
            }
            if (it == m_LastAlloc)
                break;
        }
        m_Root = -1;
        m_NumElements = 0;
    }

    void Purge() {
        RemoveAll();
        m_FirstFree = -1;
        m_Elements.Purge();
        m_LastAlloc = -1;
    }

    ~RBTreeDtorInt() {
        Purge();
    }
};

// 0x6cbb50 (0x50) - CUtlRBTree<T, short> destructor
template <class T, class LessFunc_t>
struct RBTreeDtorShort {
    LessFunc_t m_LessFunc; // +0x00
    UtlMem<RBNode<T, short>, short> m_Elements;
    short m_Root;
    short m_NumElements;
    short m_FirstFree;
    short m_LastAlloc;

    bool IsValidIndex(short i) const {
        intptr_t idx = i;
        if (idx < 0 || idx >= m_Elements.NumAllocated())
            return false;
        if (i > m_LastAlloc)
            return false;
        if (i == (short)-1)
            return false;
        return m_Elements[i].m_Left != i;
    }

    void RemoveAll() {
        if (m_LastAlloc == (short)-1)
            return;
        for (short it = m_Elements.First(); m_Elements.IsValidIterator(it); it = m_Elements.Next(it)) {
            if (IsValidIndex(it)) {
                m_Elements[it].m_Right = m_FirstFree;
                m_Elements[it].m_Left = it;
                m_FirstFree = it;
            }
            if (it == m_LastAlloc)
                break;
        }
        m_Root = (short)-1;
        m_NumElements = 0;
    }

    void Purge() {
        RemoveAll();
        m_FirstFree = (short)-1;
        m_Elements.Purge();
        m_LastAlloc = (short)-1;
    }

    ~RBTreeDtorShort() {
        Purge();
    }
};

struct Payload12 { uint32_t a, b, c; };
struct Payload40 { uint64_t a, b, c, d, e; };
struct Payload48 { uint64_t a, b, c, d, e, f; };
struct Payload72 { uint64_t a, b, c, d, e, f, g, h, i; };
struct Payload72s { uint64_t a, b, c, d, e, f, g, h, i; };
struct PtrLess { void* m_pFn; };
struct DualPtrLess { void* m_pOwner; void* m_pFn; };

static_assert(sizeof(RBNode<Payload12, int>) == 0x1c, "0x1c");
static_assert(sizeof(RBNode<Payload40, int>) == 0x38, "0x38");
static_assert(sizeof(RBNode<Payload48, int>) == 0x40, "0x40");
static_assert(sizeof(RBNode<Payload72, int>) == 0x58, "0x58");
static_assert(sizeof(RBNode<Payload72s, short>) == 0x50, "0x50");

template struct RBTreeDtorInt<Payload12, PtrLess>;           // client.dll:0x6ad870
template struct RBTreeDtorInt<Payload40, PtrLess>;           // client.dll:0x6adb60
template struct RBTreeDtorInt<Payload48, PtrLess>;           // client.dll:0x6adc40
template struct RBTreeDtorInt<Payload72, PtrLess>;           // client.dll:0x6ada80
template struct RBTreeDtorShort<Payload72s, DualPtrLess>;    // client.dll:0x6cbb50

// ---------------------------------------------------------------------------
// 0x883910 (377 B) - Pool + short-indexed linked list + heap ptr
// ---------------------------------------------------------------------------
struct Bucket24 {
    uint64_t m_nField00;
    uint64_t m_nField08;
    uint16_t m_nSelf;    // +0x10
    uint16_t m_nNext;    // +0x12
    uint32_t m_nField14; // +0x14
};
static_assert(sizeof(Bucket24) == 0x18, "Bucket24");

struct Link10 {
    uint16_t m_Prev;     // +0x00
    uint16_t m_Next;     // +0x02
    uint16_t m_Used;     // +0x04
    uint16_t m_ListPrev; // +0x06
    uint16_t m_ListNext; // +0x08
};
static_assert(sizeof(Link10) == 0x0a, "Link10");

struct IndexedFreeListDtor {
    UtlMem<Bucket24> m_Buckets; // +0x00
    UtlMem<Link10> m_Links;     // +0x10
    uint16_t m_Head;            // +0x20
    uint16_t m_Tail;            // +0x22
    uint16_t m_FirstFree;       // +0x24
    uint16_t m_Count;           // +0x26
    uint16_t m_NumAlloced;      // +0x28
    uint16_t m_LastAlloc;       // +0x2a
    uint32_t m_nReserved2C;     // +0x2c
    uint64_t m_nField30;        // +0x30
    void* m_pHeapBuf;           // +0x38
    uint16_t m_nBucketCount;    // +0x40
    uint16_t m_nActiveCount;    // +0x42
    uint32_t m_nBucketCap;      // +0x44

    ~IndexedFreeListDtor() {
        uint32_t nCap = m_nBucketCap;
        if (nCap != 0) {
            uint16_t prev = 0xFFFF;
            for (int i = static_cast<int>(nCap) - 1; i >= 0; --i) {
                uint16_t idx = static_cast<uint16_t>(i);
                m_Buckets[idx].m_nNext = prev;
                m_Buckets[idx].m_nSelf = idx;
                prev = idx;
            }
            m_nBucketCount = 0;
            for (uint16_t cur = m_Head; cur != 0xFFFF; cur = m_Links[cur].m_ListNext) {
                m_Links[cur].m_Prev = 0xFFFF;
                m_Links[cur].m_Next = 0xFFFF;
                m_Links[cur].m_Used = 0;
            }
            m_nActiveCount = 0;
        }
        if (m_pHeapBuf) {
            g_pMemAlloc->Free(m_pHeapBuf);
        }
        if (m_LastAlloc != 0xFFFF) {
            uint16_t cur = m_Head;
            while (cur != 0xFFFF) {
                Link10& elem = m_Links[cur];
                uint16_t next = elem.m_ListNext;
                elem.m_ListPrev = cur;
                elem.m_ListNext = (next == 0xFFFF) ? m_FirstFree : next;
                cur = next;
            }
            if (m_Head != 0xFFFF) {
                m_FirstFree = m_Head;
            }
            m_Head = 0xFFFF;
            m_Tail = 0xFFFF;
            m_Count = 0;
        }
    }
};
static_assert(offsetof(IndexedFreeListDtor, m_Links) == 0x10, "m_Links");
static_assert(offsetof(IndexedFreeListDtor, m_Head) == 0x20, "m_Head");
static_assert(offsetof(IndexedFreeListDtor, m_LastAlloc) == 0x2a, "m_LastAlloc");
static_assert(offsetof(IndexedFreeListDtor, m_pHeapBuf) == 0x38, "m_pHeapBuf");
static_assert(offsetof(IndexedFreeListDtor, m_nBucketCap) == 0x44, "m_nBucketCap");

void ForceEmitIndexedFreeList(IndexedFreeListDtor* p) {
    p->~IndexedFreeListDtor();
}

} // namespace r32_dtors
