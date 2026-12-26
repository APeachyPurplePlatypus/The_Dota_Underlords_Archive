// src: str (`public/tier1/utlrbtree.h`) - ~CUtlRBTree destructors (release layout without debug m_pElements):
//   server.dll @ 0x2d8d20 (218 B, 28B node, int index)
//   server.dll @ 0x333270 (283 B, 80B node, short index)
#include "source2/tier1/utlmemory.h"

template <class I>
struct RBTreeLinks_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct RBTreeNode_t : public RBTreeLinks_t<I> {
    T m_Data;
};

template <class T, class I, class L>
class CUtlRBTree {
public:
    typedef RBTreeNode_t<T, I> Node_t;
    typedef CUtlMemory<Node_t, I> Mem_t;

    static I InvalidIndex() { return (I)~0; }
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

    void FreeNode(I i) {
        Destruct(&m_Elements[i].m_Data);
        SetRightChild(i, m_FirstFree);
        SetLeftChild(i, i);
        m_FirstFree = i;
    }

    void RemoveAll() {
        if (m_LastAlloc.index == InvalidIndex())
            return;
        for (typename Mem_t::Iterator_t it = m_Elements.First();
             it.index != InvalidIndex();
             it = m_Elements.Next(it)) {
            I i = m_Elements.GetIndex(it);
            if (IsValidIndex(i)) {
                FreeNode(i);
            }
            if (i == m_LastAlloc.index)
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

    ~CUtlRBTree() {
        Purge();
    }

    L m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;
};

struct RBTreeElem12_t { uint32_t m_a, m_b, m_c; };
struct RBTreeElem72_t {
    uint64_t m_a, m_b, m_c;
    uint64_t m_d, m_e, m_f;
    uint64_t m_g, m_h, m_i;
};
struct RBTreeLessFunctor16_t { uint64_t m_a, m_b; };

typedef bool (*RBTreeLessFunc12_t)(const RBTreeElem12_t&, const RBTreeElem12_t&);

static_assert(sizeof(RBTreeNode_t<RBTreeElem12_t, int>) == 0x1c, "28B node");
static_assert(sizeof(RBTreeNode_t<RBTreeElem72_t, short>) == 0x50, "80B node");

template class CUtlRBTree<RBTreeElem12_t, int, RBTreeLessFunc12_t>;
template class CUtlRBTree<RBTreeElem72_t, short, RBTreeLessFunctor16_t>;
