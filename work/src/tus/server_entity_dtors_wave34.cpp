// src: server.dll Zero-Vcall Container Destructors Wave 34 (canonical 14.29.30148):
//      0xa1b9d0 CNavMeshCellTables::~CNavMeshCellTables (317 B)
//      0xa04b10 CNavMeshNodeTables::~CNavMeshNodeTables (302 B)
//      0x1d3aa0 CDACAbilityMapOwner::~CDACAbilityMapOwner (340 B)
//      0x2ad210 CDACEconMapOwner::~CDACEconMapOwner (314 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// ============================================================================
// Common helpers
// ============================================================================
struct NavCellHashEntry20_t {
    int32_t m_nHash;
    uint32_t m_aPayload[4];
};
static_assert(sizeof(NavCellHashEntry20_t) == 0x14, "NavCellHashEntry20_t");

class CNavCellHashtable20 {
public:
    ~CNavCellHashtable20() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            NavCellHashEntry20_t* pEntries = m_Memory.Base();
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

    CUtlMemory<NavCellHashEntry20_t> m_Memory;
    int32_t m_nElements;
    uint32_t m_nMinSize;
    uint64_t m_bSizeLocked;
};
static_assert(sizeof(CNavCellHashtable20) == 0x20, "CNavCellHashtable20");

template <typename T>
class CUtlMemoryBF34 {
public:
    ~CUtlMemoryBF34() { Purge(); }
    void Purge() {
        if ((m_nRawGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    T* m_pMemory;
    int32_t m_nAllocationCount;
    union {
        int32_t m_nRawGrowSize;
        struct {
            uint32_t m_nGrowSize : 30;
            uint32_t m_bExternalBuffer : 1;
            uint32_t m_bConstBuffer : 1;
        };
    };
};

template <typename T, typename I>
struct Wave34RBTreeNode_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
    T m_Data;
};

template <typename T, typename I>
class CWave34RBTree {
public:
    typedef Wave34RBTreeNode_t<T, I> Node_t;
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

    ~CWave34RBTree() { Purge(); }

    void* m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;
};

// ============================================================================
// 1. server.dll:0xa1b9d0 (317 B) — CNavMeshCellTables::~CNavMeshCellTables
// ============================================================================
class CNavMeshCellTables {
public:
    CUtlVector<uint64_t> m_vecCells;     // +0x00
    CNavCellHashtable20 m_htEdges;       // +0x18
    CNavCellHashtable20 m_htPortals;     // +0x38

    ~CNavMeshCellTables();
};
static_assert(offsetof(CNavMeshCellTables, m_htEdges) == 0x18, "m_htEdges");
static_assert(offsetof(CNavMeshCellTables, m_htPortals) == 0x38, "m_htPortals");

CNavMeshCellTables::~CNavMeshCellTables() {}

// ============================================================================
// 2. server.dll:0xa04b10 (302 B) — CNavMeshNodeTables::~CNavMeshNodeTables
// ============================================================================
class CNavMeshNodeTables {
public:
    CUtlVector<uint64_t> m_vecNodes;     // +0x00
    CUtlVector<uint64_t> m_vecLinks;     // +0x18
    uint64_t m_aNodeMid[3];              // +0x30..+0x47
    CNavCellHashtable20 m_htNodeLookup;  // +0x48

    ~CNavMeshNodeTables();
};
static_assert(offsetof(CNavMeshNodeTables, m_vecLinks) == 0x18, "m_vecLinks");
static_assert(offsetof(CNavMeshNodeTables, m_htNodeLookup) == 0x48, "m_htNodeLookup");

CNavMeshNodeTables::~CNavMeshNodeTables() {}

// ============================================================================
// 3. server.dll:0x1d3aa0 (340 B) — CDACAbilityMapOwner::~CDACAbilityMapOwner
// ============================================================================
struct AbilityTreeVal8_t {
    uint64_t m_ullValue;
};
static_assert(sizeof(Wave34RBTreeNode_t<AbilityTreeVal8_t, uint16_t>) == 0x10, "Node16");

class CDACAbilityMapOwner {
public:
    uint64_t m_nOwnerId;                                      // +0x00
    CUtlVector<uint64_t> m_vecEntries;                        // +0x08..+0x1f
    CWave34RBTree<AbilityTreeVal8_t, uint16_t> m_treeLookup;  // +0x20

    ~CDACAbilityMapOwner();
};
static_assert(offsetof(CDACAbilityMapOwner, m_vecEntries) == 0x08, "m_vecEntries");
static_assert(offsetof(CDACAbilityMapOwner, m_treeLookup) == 0x20, "m_treeLookup");
using AbilityRBTree_t = CWave34RBTree<AbilityTreeVal8_t, uint16_t>;
static_assert(offsetof(AbilityRBTree_t, m_LastAlloc) == 0x1e, "m_LastAlloc16");

CDACAbilityMapOwner::~CDACAbilityMapOwner() {}

// ============================================================================
// 4. server.dll:0x2ad210 (314 B) — CDACEconMapOwner::~CDACEconMapOwner
// ============================================================================
struct EconTreeVal8_t {
    uint64_t m_ullValue;
};
static_assert(sizeof(Wave34RBTreeNode_t<EconTreeVal8_t, int32_t>) == 0x18, "Node24");

class CDACEconMapOwner {
public:
    uint64_t m_aOwnerPrefix[2];                             // +0x00..+0x0f
    CUtlVector<uint64_t> m_vecItems;                        // +0x10..+0x27
    CWave34RBTree<EconTreeVal8_t, int32_t> m_treeItems;     // +0x28

    ~CDACEconMapOwner();
};
static_assert(offsetof(CDACEconMapOwner, m_vecItems) == 0x10, "m_vecItems");
static_assert(offsetof(CDACEconMapOwner, m_treeItems) == 0x28, "m_treeItems");
using EconRBTree_t = CWave34RBTree<EconTreeVal8_t, int32_t>;
static_assert(offsetof(EconRBTree_t, m_LastAlloc) == 0x24, "m_LastAlloc32");

CDACEconMapOwner::~CDACEconMapOwner() {}
