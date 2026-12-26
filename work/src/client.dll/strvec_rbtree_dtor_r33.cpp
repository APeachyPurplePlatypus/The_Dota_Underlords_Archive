// src: guess - CUtlVector<OwnedStr> + CUtlRBTree<Payload16, int> destructor
// client.dll:0x87ec50 (367 B, build 552)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmemory.h"

namespace strvec_rbtree_dtor_r33 {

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
    CUtlMemory<OwnedStr8> m_Memory;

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
    uint64_t m_Key;
    uint64_t m_Value;
};
static_assert(sizeof(RbNode32) == 0x20, "RbNode32");

struct RbTreeWithCleanup {
    typedef CUtlMemory<RbNode32, int> Mem_t;

    void PreRemoveAll(); // src: client.dll:0x6b0ca0

    void* m_pLessFunc;           // +0x00
    Mem_t m_Elements;            // +0x08
    int m_Root;                  // +0x18
    int m_NumElements;           // +0x1c
    int m_FirstFree;             // +0x20
    Mem_t::Iterator_t m_LastAlloc; // +0x24

    static int InvalidIndex() { return -1; }
    int LeftChild(int i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    void SetLeftChild(int i, int child) { m_Elements[i].m_Left = child; }
    void SetRightChild(int i, int child) { m_Elements[i].m_Right = child; }

    bool IsValidIndex(int i) const {
        if (!m_Elements.IsIdxValid(i)) {
            return false;
        }
        if (m_Elements.IsIdxAfter(i, m_LastAlloc)) {
            return false;
        }
        return LeftChild(i) != i;
    }

    void RemoveAll() {
        if (m_LastAlloc.index == InvalidIndex()) {
            return;
        }
        for (Mem_t::Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
            int i = m_Elements.GetIndex(it);
            if (IsValidIndex(i)) {
                SetRightChild(i, m_FirstFree);
                SetLeftChild(i, i);
                m_FirstFree = i;
            }
            if (it.index == m_LastAlloc.index) {
                break;
            }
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

} // namespace strvec_rbtree_dtor_r33
