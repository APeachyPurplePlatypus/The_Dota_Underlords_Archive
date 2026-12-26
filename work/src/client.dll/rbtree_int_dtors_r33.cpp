// src: guess - CUtlRBTree<T, int> destructors (payload sizes 0x1c, 0x38, 0x40, 0x58)
// client.dll:0x6ad870 (218 B), 0x6adb60 (218 B), 0x6ada80 (218 B), 0x6adc40 (221 B)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmemory.h"

namespace rbtree_int_dtors_r33 {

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

template <class T, class I, class LessFunc_t>
struct RBTreeDtor {
    typedef CUtlMemory<RBNode<T, I>, I> Mem_t;

    LessFunc_t m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;

    static I InvalidIndex() { return static_cast<I>(~0); }
    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    void SetLeftChild(I i, I child) { m_Elements[i].m_Left = child; }
    void SetRightChild(I i, I child) { m_Elements[i].m_Right = child; }

    bool IsValidIndex(I i) const {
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
        for (typename Mem_t::Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
            I i = m_Elements.GetIndex(it);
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

    ~RBTreeDtor() {
        Purge();
    }
};

struct Entry12 {
    uint32_t m_Key;
    uint32_t m_Value;
    uint32_t m_Flags;
};

struct Entry40 {
    uint64_t m_Words[5];
};

struct Entry48 {
    uint64_t m_Words[6];
};

struct Entry72 {
    uint64_t m_Words[9];
};

struct PtrLess {
    void* m_pFn;
};

static_assert(sizeof(RBNode<Entry12, int>) == 0x1c, "node 0x1c");
static_assert(sizeof(RBNode<Entry40, int>) == 0x38, "node 0x38");
static_assert(sizeof(RBNode<Entry48, int>) == 0x40, "node 0x40");
static_assert(sizeof(RBNode<Entry72, int>) == 0x58, "node 0x58");

template struct RBTreeDtor<Entry12, int, PtrLess>; // client.dll:0x6ad870
template struct RBTreeDtor<Entry40, int, PtrLess>; // client.dll:0x6adb60
template struct RBTreeDtor<Entry72, int, PtrLess>; // client.dll:0x6ada80
template struct RBTreeDtor<Entry48, int, PtrLess>; // client.dll:0x6adc40

} // namespace rbtree_int_dtors_r33
