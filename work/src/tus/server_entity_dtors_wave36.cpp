// src: server.dll Zero-Vcall Container Destructors Wave 36 (canonical 14.29.30148):
//      0x88d130 CUtlHashLinkedPoolOwner::~CUtlHashLinkedPoolOwner (268 B)
//      0x448760 CAnimTagDerivedDtor::~CAnimTagDerivedDtor (268 B)
//      0xa433b0 CNavRBTree24::~CNavRBTree24 (249 B)
//      0xa431a0 CNavRBTree40::~CNavRBTree40 (249 B)
//      0xa430a0 CNavRBTree32::~CNavRBTree32 (243 B)
//      0x378c50 CEntityRBTree80::Purge (242 B)
//      0x9df900 CNavBreadthFirstSearch::~CNavBreadthFirstSearch (245 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

// ============================================================================
// Common RBTree helper (Source 2 CUtlRBTree::RemoveAll / Purge)
// ============================================================================
template <typename T, typename I>
struct Wave36RBTreeNode_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
    T m_Data;
};

template <typename T, typename I>
class CWave36RBTree {
public:
    typedef Wave36RBTreeNode_t<T, I> Node_t;
    typedef CUtlMemory<Node_t, I> Mem_t;
    static constexpr I InvalidIndex() { return static_cast<I>(~0); }

    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    void SetLeftChild(I i, I child) { m_Elements[i].m_Left = child; }
    void SetRightChild(I i, I child) { m_Elements[i].m_Right = child; }

    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }

    void RemoveAll() {
        if (m_LastAlloc.index == InvalidIndex())
            return;
        for (typename Mem_t::Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
            I i = m_Elements.GetIndex(it);
            if (IsValidIndex(i)) {
                SetRightChild(i, m_FirstFree);
                SetLeftChild(i, i);
                m_FirstFree = i;
            }
            if (it.index == m_LastAlloc.index)
                break;
        }
        m_Root = InvalidIndex();
        m_NumElements = 0;
    }

    void Purge() {
        RemoveAll();
        m_FirstFree = InvalidIndex();
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }

    ~CWave36RBTree() { Purge(); }

    void* m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;
};

// ============================================================================
// 1. server.dll:0x88d130 (268 B) — CUtlHashLinkedPoolOwner::~CUtlHashLinkedPoolOwner
// ============================================================================
struct HashEntry4W36_t {
    int16_t m_nHash;
    uint16_t m_nValue;
};
static_assert(sizeof(HashEntry4W36_t) == 4, "HashEntry4W36_t");

class CUtlHashTable4W36 {
public:
    ~CUtlHashTable4W36() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            HashEntry4W36_t* pEntries = m_Memory.Base();
            for (int32_t i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                if (pEntries[i].m_nHash >= 0) {
                    pEntries[i].m_nHash = static_cast<int16_t>(0x8000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nElements = 0;
        }
    }

    CUtlMemory<HashEntry4W36_t> m_Memory;
    int32_t m_nElements;
    uint32_t m_nMinSize;
    uint64_t m_bSizeLocked;
};
static_assert(sizeof(CUtlHashTable4W36) == 0x20, "CUtlHashTable4W36");

struct LinkedPoolElem16W36_t {
    uint64_t m_aPayload[2];
};

class CUtlHashLinkedPoolOwner {
public:
    ~CUtlHashLinkedPoolOwner();

    CUtlHashTable4W36 m_Hash;                                    // +0x00..+0x1f
    CUtlLinkedList<LinkedPoolElem16W36_t, uint16_t> m_List;      // +0x20..+0x47
};
static_assert(offsetof(CUtlHashLinkedPoolOwner, m_List) == 0x20, "m_List");

CUtlHashLinkedPoolOwner::~CUtlHashLinkedPoolOwner() {}

// ============================================================================
// 2. server.dll:0x448760 (268 B) — CAnimTagDerivedDtor::~CAnimTagDerivedDtor
// ============================================================================
class CAnimTagBase3A36F0 {
public:
    ~CAnimTagBase3A36F0(); // src: server.dll:0x3a36f0
    uint64_t m_aBaseData[0x830 / 8];
};
static_assert(sizeof(CAnimTagBase3A36F0) == 0x830, "CAnimTagBase3A36F0");

struct CAnimSmallBuf10 {
    ~CAnimSmallBuf10() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pHeap);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pHeap = nullptr;
        m_nCount = 0;
    }
    void* m_pHeap;           // +0x00
    uint16_t m_nCount;       // +0x08
    uint16_t m_nFlags;       // +0x0a
    uint32_t m_nBufAlign;    // +0x0c
};
static_assert(sizeof(CAnimSmallBuf10) == 0x10, "CAnimSmallBuf10");

class CAnimTagEntity448760 : public CAnimTagBase3A36F0 {
public:
    ~CAnimTagEntity448760();

    CAnimSmallBuf10 m_Buf830;            // +0x830..+0x83f
    uint64_t m_aMid840[3];               // +0x840..+0x857
    CAnimSmallBuf10 m_Buf858;            // +0x858..+0x867
    CUtlVector<uint64_t> m_vecTags;      // +0x868..+0x87f
};
static_assert(offsetof(CAnimTagEntity448760, m_Buf830) == 0x830, "m_Buf830");
static_assert(offsetof(CAnimTagEntity448760, m_Buf858) == 0x858, "m_Buf858");
static_assert(offsetof(CAnimTagEntity448760, m_vecTags) == 0x868, "m_vecTags");

CAnimTagEntity448760::~CAnimTagEntity448760() {}

// ============================================================================
// 3. server.dll:0xa433b0 (249 B) — CNavRBTree24::~CNavRBTree24
// ============================================================================
struct NavVal8_t { uint64_t m_ullVal; };
static_assert(sizeof(Wave36RBTreeNode_t<NavVal8_t, uint32_t>) == 0x18, "Node24u");

template <typename T, typename I>
class CWave36RBTreeDirect {
public:
    typedef Wave36RBTreeNode_t<T, I> Node_t;
    typedef CUtlMemory<Node_t, I> Mem_t;
    static constexpr I InvalidIndex() { return static_cast<I>(~0); }

    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    void SetLeftChild(I i, I child) { m_Elements[i].m_Left = child; }
    void SetRightChild(I i, I child) { m_Elements[i].m_Right = child; }

    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }

    void RemoveAll() {
        if (m_LastAlloc.index == InvalidIndex())
            return;
        for (typename Mem_t::Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
            I i = m_Elements.GetIndex(it);
            if (IsValidIndex(i)) {
                SetRightChild(i, m_FirstFree);
                SetLeftChild(i, i);
                m_FirstFree = i;
            }
            if (it.index == m_LastAlloc.index)
                break;
        }
        m_Root = InvalidIndex();
        m_NumElements = 0;
    }

    void Purge() {
        RemoveAll();
        m_FirstFree = InvalidIndex();
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }

    ~CWave36RBTreeDirect();

    void* m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;
};

template <typename T, typename I>
CWave36RBTreeDirect<T, I>::~CWave36RBTreeDirect() {
    Purge();
}

template class CWave36RBTreeDirect<NavVal8_t, uint32_t>;

// ============================================================================
// 4. server.dll:0xa431a0 (249 B) — CNavRBTree40::~CNavRBTree40
// ============================================================================
struct NavVal24_t { uint64_t m_aVals[3]; };
static_assert(sizeof(Wave36RBTreeNode_t<NavVal24_t, uint32_t>) == 0x28, "Node40u");
template class CWave36RBTreeDirect<NavVal24_t, uint32_t>;

// ============================================================================
// 5. server.dll:0xa430a0 (243 B) — CNavRBTree32::~CNavRBTree32
// ============================================================================
struct NavVal16_t { uint64_t m_aVals[2]; };
static_assert(sizeof(Wave36RBTreeNode_t<NavVal16_t, uint32_t>) == 0x20, "Node32u");
template class CWave36RBTreeDirect<NavVal16_t, uint32_t>;

// ============================================================================
// 6. server.dll:0x378c50 (242 B) — CEntityRBTree80::Purge
// ============================================================================
struct EntityTreeVal72W36_t { uint64_t m_aFields[9]; };
static_assert(sizeof(Wave36RBTreeNode_t<EntityTreeVal72W36_t, int16_t>) == 0x50, "Node80s");

class CEntityRBTree80Purger : public CWave36RBTree<EntityTreeVal72W36_t, int16_t> {
public:
    void PurgeTree();
};

void CEntityRBTree80Purger::PurgeTree() {
    Purge();
}

// ============================================================================
// 7. server.dll:0x9df900 (245 B) — CNavBreadthFirstSearch::~CNavBreadthFirstSearch
// ============================================================================
class IStdFuncImpl {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void DeleteThis(bool bDeallocate) = 0; // +0x20
};

class CStdFunc64 {
public:
    ~CStdFunc64() {
        if (m_pImpl) {
            m_pImpl->DeleteThis(m_pImpl != reinterpret_cast<IStdFuncImpl*>(m_aStorage));
            m_pImpl = nullptr;
        }
    }
    uint64_t m_aStorage[7]; // +0x00..+0x37
    IStdFuncImpl* m_pImpl;  // +0x38
};
static_assert(sizeof(CStdFunc64) == 0x40, "CStdFunc64");

struct NavBFSHashEntry28_t {
    int32_t m_nHash;
    uint32_t m_aPayload[6];
};
static_assert(sizeof(NavBFSHashEntry28_t) == 0x1c, "NavBFSHashEntry28_t");

class CNavBFSHashtable28 {
public:
    ~CNavBFSHashtable28() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            NavBFSHashEntry28_t* pEntries = m_Memory.Base();
            for (int32_t i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                if (pEntries[i].m_nHash >= 0) {
                    pEntries[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nElements = 0;
        }
    }

    CUtlMemory<NavBFSHashEntry28_t> m_Memory;
    int32_t m_nElements;
    uint32_t m_nMinSize;
    uint64_t m_bSizeLocked;
};
static_assert(sizeof(CNavBFSHashtable28) == 0x20, "CNavBFSHashtable28");

class CPathCostBase {
public:
    virtual float EvalCost() const { return 0.0f; }
    ~CPathCostBase() {}
    uint64_t m_nCostFlags; // +0x08
};
static_assert(sizeof(CPathCostBase) == 0x10, "CPathCostBase");

class CNavBreadthFirstSearch {
public:
    virtual void Search() {}
    ~CNavBreadthFirstSearch() {}

    CNavBFSHashtable28 m_htVisited; // +0x08..+0x27
    uint64_t m_nSearchFlags;        // +0x28..+0x2f
    CStdFunc64 m_fnFilter;          // +0x30..+0x6f
    CStdFunc64 m_fnVisitor;         // +0x70..+0xaf
    uint64_t m_nCostPad;            // +0xb0..+0xb7
    CPathCostBase m_PathCost;       // +0xb8..+0xc7
};
static_assert(offsetof(CNavBreadthFirstSearch, m_htVisited) == 0x08, "m_htVisited");
static_assert(offsetof(CNavBreadthFirstSearch, m_fnFilter) == 0x30, "m_fnFilter");
static_assert(offsetof(CNavBreadthFirstSearch, m_fnVisitor) == 0x70, "m_fnVisitor");
static_assert(offsetof(CNavBreadthFirstSearch, m_PathCost) == 0xb8, "m_PathCost");
static_assert(sizeof(CNavBreadthFirstSearch) == 0xc8, "CNavBreadthFirstSearch");

class __declspec(novtable) CNavBFSDerived : public CNavBreadthFirstSearch {
public:
    ~CNavBFSDerived();
    CStdFunc64 m_fnCost;            // +0xc8..+0x107
};
static_assert(offsetof(CNavBFSDerived, m_fnCost) == 0xc8, "m_fnCost");

CNavBFSDerived::~CNavBFSDerived() {}
