// src: guess - CUtlRBTree<T, int> destructors and Purge (client.dll:0x087910, 0x123970, 0x2d32d0, 0x126d30)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmemory.h"

namespace r34_rbtree_int_dtors {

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

template <class T, class I>
struct RBTreeDtor {
    typedef CUtlMemory<RBNode<T, I>, I> Mem_t;

    void* m_pLessFunc;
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

struct Payload04 {
    uint32_t m_Value;
};
struct Payload08 {
    uint64_t m_Value;
};
struct Payload10 {
    uint64_t m_Words[2];
};
struct Payload18 {
    uint64_t m_Words[3];
};

static_assert(sizeof(RBNode<Payload04, int>) == 0x14, "node 0x14");
static_assert(sizeof(RBNode<Payload08, int>) == 0x18, "node 0x18");
static_assert(sizeof(RBNode<Payload10, int>) == 0x20, "node 0x20");
static_assert(sizeof(RBNode<Payload18, int>) == 0x28, "node 0x28");

template struct RBTreeDtor<Payload08, int>; // dtor: client.dll:0x087910, server.dll:0x1f40c0
template struct RBTreeDtor<Payload04, int>; // dtor: client.dll:0x123970
template struct RBTreeDtor<Payload18, int>; // dtor: client.dll:0x2d32d0
template struct RBTreeDtor<Payload10, int>; // Purge: client.dll:0x126d30, server.dll:0x1f9ec0

} // namespace r34_rbtree_int_dtors
