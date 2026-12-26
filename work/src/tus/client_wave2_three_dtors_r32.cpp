// src: guess - three small multi-free container destructors
// client.dll:0x660af0 (439 B), 0x7d0740 (346 B), 0x87ec50 (367 B)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

namespace r32_w2 {

template <class T>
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
    T& operator[](int i) { return m_pMemory[i]; }
    const T& operator[](int i) const { return m_pMemory[i]; }
};

template <class T>
struct UtlVec {
    int m_Size;         // +0x00
    UtlMem<T> m_Memory; // +0x08

    ~UtlVec() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec<void*>) == 0x18, "UtlVec");

// ---------------------------------------------------------------------------
// 0x660af0 (439 B) - CUtlHashMap with intrusive EntRefNode_t inside Node_t (0x50 B)
// ---------------------------------------------------------------------------
struct RefNode_t;
struct RefTarget_t {
    uint64_t m_nHeader;
    RefNode_t* m_pHead; // +0x08
};

struct RefNode_t {
    RefNode_t* m_pNext;     // +0x00
    RefNode_t* m_pPrev;     // +0x08
    RefTarget_t* m_pTarget; // +0x10

    ~RefNode_t() {
        if (m_pTarget) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pTarget->m_pHead == this) {
                RefNode_t* pNext = m_pNext;
                m_pTarget->m_pHead = pNext;
                if (pNext) {
                    pNext->m_pPrev = nullptr;
                }
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_pTarget = nullptr;
        }
    }
};
static_assert(sizeof(RefNode_t) == 0x18, "RefNode_t");

struct HashBitVec {
    void Resize(int nBits); // src: client.dll:0xc0a7c0
    ~HashBitVec();          // src: client.dll:0xc0a780

    uint64_t m_nData[3]; // +0x00..+0x17
};
static_assert(sizeof(HashBitVec) == 0x18, "HashBitVec");

struct HashRefNode80 {
    uint64_t m_nData00[5]; // +0x00..+0x27
    RefNode_t m_Ref28;     // +0x28..+0x3f
    uint64_t m_nData40;    // +0x40
    int m_nNextNode;       // +0x48 (<-1 = free)
    uint32_t m_nFlags4C;   // +0x4c
};
static_assert(sizeof(HashRefNode80) == 0x50, "HashRefNode80");

struct HashRefMapDtor {
    UtlVec<uint32_t> m_Buckets; // +0x00
    HashBitVec m_BitVec;        // +0x18
    UtlMem<HashRefNode80> m_Nodes; // +0x30
    int m_iFreeListHead;        // +0x40
    int m_cElements;            // +0x44
    int m_nMaxElement;          // +0x48
    int m_nMinRehashedBucket;   // +0x4c
    int m_nMaxRehashedBucket;   // +0x50

    void Purge() {
        if (m_cElements > 0) {
            for (int i = 0; i < m_nMaxElement; ++i) {
                if (i >= 0 && i < m_nMaxElement && m_Nodes[i].m_nNextNode >= -1) {
                    m_Nodes[i].m_Ref28.~RefNode_t();
                }
            }
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iFreeListHead = -1;
        m_nMinRehashedBucket = -1;
        m_nMaxRehashedBucket = -1;
        m_BitVec.Resize(0);
        m_Buckets.m_Size = 0;
        m_Buckets.m_Memory.Purge();
        m_Nodes.Purge();
    }

    ~HashRefMapDtor();
};
static_assert(offsetof(HashRefMapDtor, m_BitVec) == 0x18, "m_BitVec");
static_assert(offsetof(HashRefMapDtor, m_Nodes) == 0x30, "m_Nodes");
static_assert(offsetof(HashRefMapDtor, m_cElements) == 0x44, "m_cElements");
static_assert(offsetof(HashRefMapDtor, m_nMaxElement) == 0x48, "m_nMaxElement");

HashRefMapDtor::~HashRefMapDtor() {
    Purge();
}

// ---------------------------------------------------------------------------
// 0x7d0740 (346 B) - Hashtable (0x14-byte entries) + UtlVec + SubObj + UtlVec
// ---------------------------------------------------------------------------
struct HtEntry20 {
    int32_t m_nFlagsAndHash; // +0x00 (high bit = empty)
    uint32_t m_nData[4];     // +0x04..+0x13
};
static_assert(sizeof(HtEntry20) == 0x14, "HtEntry20");

struct HtSubObj {
    void Clear(void (*pfn)(void*)); // src: client.dll:0xc07410
    ~HtSubObj();                    // src: client.dll:0xc068d0

    uint64_t m_nData[7]; // +0x00..+0x37
};
static_assert(sizeof(HtSubObj) == 0x38, "HtSubObj");

extern void HtEntryCallback(void*); // src: client.dll:0x7e3e60

struct HashTableTwoVecDtor {
    UtlMem<HtEntry20> m_Table;  // +0x00
    int m_nCount;               // +0x10
    uint32_t m_nMinSize;        // +0x14
    uint64_t m_nReserved18;     // +0x18
    UtlVec<void*> m_Vec20;      // +0x20
    HtSubObj m_Sub38;           // +0x38
    UtlVec<void*> m_Vec70;      // +0x70

    void RemoveAllTable() {
        if (m_nCount != 0) {
            for (int i = m_Table.m_nAllocationCount - 1; i >= 0; --i) {
                if (m_Table[i].m_nFlagsAndHash >= 0) {
                    m_Table[i].m_nFlagsAndHash = static_cast<int32_t>(0x80000000u);
                    if (--m_nCount == 0) {
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
    }

    ~HashTableTwoVecDtor();
};
static_assert(offsetof(HashTableTwoVecDtor, m_Vec20) == 0x20, "m_Vec20");
static_assert(offsetof(HashTableTwoVecDtor, m_Sub38) == 0x38, "m_Sub38");
static_assert(offsetof(HashTableTwoVecDtor, m_Vec70) == 0x70, "m_Vec70");

HashTableTwoVecDtor::~HashTableTwoVecDtor() {
    m_Vec70.m_Size = 0;
    m_Vec70.m_Memory.Purge();
    m_Sub38.Clear(&HtEntryCallback);
    m_Vec20.m_Size = 0;
    m_Vec20.m_Memory.Purge();
    RemoveAllTable();
}

// ---------------------------------------------------------------------------
// 0x87ec50 (367 B) - UtlVec<OwnedStr> + CUtlRBTree<Payload16, int> (stride 0x20)
// ---------------------------------------------------------------------------
struct OwnedStr8 {
    void* m_pData;
    void Clear(); // src: client.dll:0xaf4d00
    ~OwnedStr8() {
        if (m_pData) {
            Clear();
        }
    }
};

struct OwnedStrVec {
    int m_Size;
    UtlMem<OwnedStr8> m_Memory;

    ~OwnedStrVec() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~OwnedStr8();
        }
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(OwnedStrVec) == 0x18, "OwnedStrVec");

struct RbNode32 {
    int m_Left;
    int m_Right;
    int m_Parent;
    int m_Tag;
    uint64_t m_nA;
    uint64_t m_nB;
};
static_assert(sizeof(RbNode32) == 0x20, "RbNode32");

struct RbTreeWithCleanup {
    void PreRemoveAll(); // src: client.dll:0x6b0ca0

    void* m_pLessFunc;           // +0x00
    UtlMem<RbNode32> m_Elements; // +0x08
    int m_Root;                  // +0x18
    int m_NumElements;           // +0x1c
    int m_FirstFree;             // +0x20
    int m_LastAlloc;             // +0x24

    bool IsValidIndex(int i) const {
        return i >= 0 && i < m_Elements.NumAllocated() && i <= m_LastAlloc && m_Elements[i].m_Left != i;
    }

    void RemoveAll() {
        if (m_LastAlloc == -1)
            return;
        for (int it = 0; it < m_Elements.NumAllocated(); ++it) {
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

    ~RbTreeWithCleanup() {
        PreRemoveAll();
        Purge();
    }
};

struct StrVecRbTreeDtor {
    OwnedStrVec m_Strings;    // +0x00
    RbTreeWithCleanup m_Tree; // +0x18

    ~StrVecRbTreeDtor();
};
static_assert(offsetof(StrVecRbTreeDtor, m_Tree) == 0x18, "m_Tree");

StrVecRbTreeDtor::~StrVecRbTreeDtor() {
}

} // namespace r32_w2
