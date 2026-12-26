// src: guess - game-domain CUtlRBTree::~CUtlRBTree and CUtlRBTree::Purge instantiations (2-DLL twins with client.dll)

#include <stdint.h>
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

template <class T, class I = int, typename L = bool (*)(const T&, const T&), class M = CUtlMemory<RBTreeNode_t<T, I>, I> >
class CUtlRBTreeLocal {
public:
    typedef RBTreeNode_t<T, I> Node_t;
    typedef typename M::Iterator_t Iterator_t;

    L m_LessFunc;
    M m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    Iterator_t m_LastAlloc;
    Node_t* m_pElements;

    static I InvalidIndex() { return (I)~0; }

    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }

    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }

    ~CUtlRBTreeLocal() { Purge(); }

    void RemoveAll() {
        if (m_LastAlloc.index != InvalidIndex()) {
            for (Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
                I i = m_Elements.GetIndex(it);
                if (IsValidIndex(i)) {
                    m_Elements[i].m_Data.~T();
                    m_Elements[i].m_Right = m_FirstFree;
                    m_Elements[i].m_Left = i;
                    m_FirstFree = i;
                }
                if (it.index == m_LastAlloc.index)
                    break;
            }
            m_Root = InvalidIndex();
            m_NumElements = 0;
        }
        m_FirstFree = InvalidIndex();
    }

    void Purge() {
        RemoveAll();
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }
};

struct TreeElem4 {
    uint32_t value;
};

struct TreeElem8 {
    uint64_t value;
};

struct TreeElem12 {
    uint32_t words[3];
};

struct TreeElem16 {
    uint64_t words[2];
};

struct TreeElem24 {
    uint64_t words[3];
};

struct TreeElem40 {
    uint64_t words[5];
};

struct TreeElem48 {
    uint64_t words[6];
};

struct TreeElem72 {
    uint64_t words[9];
};

// src: guess - base class with vftable reset in dtor (node +0x10 for uint16_t links, node +0x18 for int links)
struct TreeNodeBase {
    virtual void OnNodeDestroyed() {}
    ~TreeNodeBase() {}
};

struct TreeElemVptr40 {
    uint64_t key;
    TreeNodeBase obj;
    uint64_t fields[3];
};

struct TreeElemVptr104 {
    uint64_t key;
    TreeNodeBase obj;
    uint64_t fields[11];
};

template class CUtlRBTreeLocal<TreeElem4, int>;
template class CUtlRBTreeLocal<TreeElem8, int>;
template class CUtlRBTreeLocal<TreeElem12, int>;
template class CUtlRBTreeLocal<TreeElem16, int>;
template class CUtlRBTreeLocal<TreeElem24, int>;
template class CUtlRBTreeLocal<TreeElem40, int>;
template class CUtlRBTreeLocal<TreeElem48, int>;
template class CUtlRBTreeLocal<TreeElem72, int>;
template class CUtlRBTreeLocal<TreeElemVptr40, unsigned short>;
template class CUtlRBTreeLocal<TreeElemVptr104, int>;

static_assert(sizeof(RBTreeNode_t<TreeElem4, int>) == 0x14, "node 0x14");
static_assert(sizeof(RBTreeNode_t<TreeElem8, int>) == 0x18, "node 0x18");
static_assert(sizeof(RBTreeNode_t<TreeElem12, int>) == 0x1c, "node 0x1c");
static_assert(sizeof(RBTreeNode_t<TreeElem16, int>) == 0x20, "node 0x20");
static_assert(sizeof(RBTreeNode_t<TreeElem24, int>) == 0x28, "node 0x28");
static_assert(sizeof(RBTreeNode_t<TreeElem40, int>) == 0x38, "node 0x38");
static_assert(sizeof(RBTreeNode_t<TreeElem48, int>) == 0x40, "node 0x40");
static_assert(sizeof(RBTreeNode_t<TreeElem72, int>) == 0x58, "node 0x58");
static_assert(sizeof(RBTreeNode_t<TreeElemVptr40, unsigned short>) == 0x30, "node 0x30");
static_assert(sizeof(RBTreeNode_t<TreeElemVptr104, int>) == 0x78, "node 0x78");
