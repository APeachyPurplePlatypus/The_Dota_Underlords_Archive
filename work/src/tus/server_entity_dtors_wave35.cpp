// src: server.dll Zero-Vcall Container Destructors Wave 35 (canonical 14.29.30148):
//      0x890f80 CUtlHashLinkedPool::Purge (293 B)
//      0x333270 CEntityRBTree80Owner::~CEntityRBTree80Owner (283 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utllinkedlist.h"

// ============================================================================
// 1. server.dll:0x890f80 (293 B) — CUtlHashLinkedPool::Purge
// ============================================================================
struct HashEntry4_t {
    int16_t m_nHash;
    uint16_t m_nValue;
};
static_assert(sizeof(HashEntry4_t) == 4, "HashEntry4_t");

class CUtlHashTable4 {
public:
    void Purge() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            HashEntry4_t* pEntries = m_Memory.Base();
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
        m_Memory.Purge();
    }

    CUtlMemory<HashEntry4_t> m_Memory; // +0x00..+0x0f
    int32_t m_nElements;               // +0x10
    uint32_t m_nMinSize;               // +0x14
    uint64_t m_bSizeLocked;            // +0x18
};
static_assert(sizeof(CUtlHashTable4) == 0x20, "CUtlHashTable4");

struct LinkedPoolElem16_t {
    uint64_t m_aPayload[2];
};
static_assert(sizeof(UtlLinkedListElem_t<LinkedPoolElem16_t, uint16_t>) == 0x18, "LinkedPoolElem24");

class CUtlHashLinkedPool {
public:
    void Purge();

    CUtlHashTable4 m_Hash;                                    // +0x00..+0x1f
    CUtlLinkedList<LinkedPoolElem16_t, uint16_t> m_List;      // +0x20..+0x47
};
static_assert(offsetof(CUtlHashLinkedPool, m_List) == 0x20, "m_List");

void CUtlHashLinkedPool::Purge() {
    m_Hash.Purge();
    m_List.RemoveAll();
    m_List.m_Memory.Purge();
    m_List.m_pElements = m_List.m_Memory.Base();
    m_List.m_FirstFree = CUtlLinkedList<LinkedPoolElem16_t, uint16_t>::InvalidIndex();
    m_List.m_NumAlloced = 0;
    m_List.m_LastAlloc = m_List.m_Memory.InvalidIterator();
}

// ============================================================================
// 2. server.dll:0x333270 (283 B) — CEntityRBTree80Owner::~CEntityRBTree80Owner
// ============================================================================
template <typename T, typename I>
struct Wave35RBTreeNode_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
    T m_Data;
};

template <typename T, typename I>
class CWave35RBTree {
public:
    typedef Wave35RBTreeNode_t<T, I> Node_t;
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

    ~CWave35RBTree() { Purge(); }

    void* m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;
};

struct EntityTreeVal72_t {
    uint64_t m_aFields[9];
};
static_assert(sizeof(Wave35RBTreeNode_t<EntityTreeVal72_t, int16_t>) == 0x50, "Node80");

class CEntityRBTree80Owner {
public:
    uint64_t m_nTreeOwnerId;                                // +0x00
    CWave35RBTree<EntityTreeVal72_t, int16_t> m_treeData;   // +0x08

    ~CEntityRBTree80Owner();
};
static_assert(offsetof(CEntityRBTree80Owner, m_treeData) == 0x08, "m_treeData");
using EntityRBTree80_t = CWave35RBTree<EntityTreeVal72_t, int16_t>;
static_assert(offsetof(EntityRBTree80_t, m_LastAlloc) == 0x1e, "m_LastAlloc16s");

CEntityRBTree80Owner::~CEntityRBTree80Owner() {}
