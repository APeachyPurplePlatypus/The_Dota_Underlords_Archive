// src: guess - destructors of structs pairing CUtlVector + CUtlRBTree (release layout):
//   server.dll @ 0x2ad210 (314 B, 24B node, int index)
//   server.dll @ 0x1d3aa0 (340 B, 16B node, unsigned short index)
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

template <class T>
class CUtlVectorSimple {
public:
    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
    ~CUtlVectorSimple() { Purge(); }
    int m_Size;
    CUtlMemory<T> m_Memory;
};

struct RBTreeElem8_t { uint64_t m_val; };
typedef bool (*RBTreeLessFunc8_t)(const RBTreeElem8_t&, const RBTreeElem8_t&);

struct CUtlVecRBTreePairInt_t {
    uint64_t m_owner;
    uint64_t m_key;
    CUtlVectorSimple<uint64_t> m_vec;
    CUtlRBTree<RBTreeElem8_t, int, RBTreeLessFunc8_t> m_tree;
};
static_assert(offsetof(CUtlVecRBTreePairInt_t, m_vec) == 0x10, "vec off");
static_assert(offsetof(CUtlVecRBTreePairInt_t, m_tree) == 0x28, "tree off");

struct CUtlVecRBTreePairU16_t {
    uint64_t m_owner;
    CUtlVectorSimple<uint64_t> m_vec;
    CUtlRBTree<RBTreeElem8_t, unsigned short, RBTreeLessFunc8_t> m_tree;
};
static_assert(offsetof(CUtlVecRBTreePairU16_t, m_vec) == 0x08, "vec off");
static_assert(offsetof(CUtlVecRBTreePairU16_t, m_tree) == 0x20, "tree off");

void DestroyVecRBTreePairInt(CUtlVecRBTreePairInt_t* p) {
    p->~CUtlVecRBTreePairInt_t();
}

void DestroyVecRBTreePairU16(CUtlVecRBTreePairU16_t* p) {
    p->~CUtlVecRBTreePairU16_t();
}
