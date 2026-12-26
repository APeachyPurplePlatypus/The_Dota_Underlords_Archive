// src: str (public/tier1/utlrbtree.h), disasm (server.dll:0x1f5640..0x1f5835, 501 B, 3 CHAININFO chunks);
//      CUtlRBTree<MapPair_t<uint64_t, MapVal48_t*>, int>::PurgeAndDeleteElements() (deletes 0x48-byte objects with 5 CUtlString members).
#define SOURCE2_NO_GLOBAL_NEW
#include <stdint.h>

#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlstring.h"

template <class I>
struct RBTreeMapLinks_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct RBTreeMapNode_t : public RBTreeMapLinks_t<I> {
    T m_Data;
};

template <class K, class T>
struct RBTreeMapPair_t {
    K key;
    T elem;
};

struct RBTreeStringRecord48_t {
    uint64_t m_nHeaderA;
    uint64_t m_nHeaderB;
    CUtlString m_strField0;
    CUtlString m_strField1;
    CUtlString m_strField2;
    CUtlString m_strField3;
    CUtlString m_strField4;
    uint64_t m_nTailA;
    uint64_t m_nTailB;
};
static_assert(sizeof(RBTreeStringRecord48_t) == 0x48, "RBTreeStringRecord48_t size");

template <class T, class I = int>
class CUtlRBTreePurgeStrings {
public:
    typedef RBTreeMapNode_t<T, I> Node_t;
    typedef CUtlMemory<Node_t, I> Mem_t;

    static I InvalidIndex() { return (I)~0; }
    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    I RightChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Right : InvalidIndex(); }
    I Parent(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Parent : InvalidIndex(); }
    bool IsRightChild(I i) const { return RightChild(Parent(i)) == i; }
    bool IsValidIndex(I i) const
    {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }

    I FirstInorder() const
    {
        I i = m_Root;
        while (LeftChild(i) != InvalidIndex())
            i = LeftChild(i);
        return i;
    }

    I NextInorder(I i) const
    {
        if (!IsValidIndex(i))
            return InvalidIndex();
        if (RightChild(i) != InvalidIndex()) {
            i = RightChild(i);
            while (LeftChild(i) != InvalidIndex())
                i = LeftChild(i);
            return i;
        }
        I parent = Parent(i);
        while (IsRightChild(i)) {
            i = parent;
            if (i == InvalidIndex())
                break;
            parent = Parent(i);
        }
        return parent;
    }

    void RemoveAll()
    {
        if (m_LastAlloc == m_Elements.InvalidIterator())
            return;
        for (typename Mem_t::Iterator_t it = m_Elements.First();
             it != m_Elements.InvalidIterator();
             it = m_Elements.Next(it)) {
            I i = m_Elements.GetIndex(it);
            if (IsValidIndex(i)) {
                m_Elements[i].m_Right = m_FirstFree;
                m_Elements[i].m_Left = i;
                m_FirstFree = i;
            }
            if (it == m_LastAlloc)
                break;
        }
        m_Root = InvalidIndex();
        m_NumElements = 0;
    }

    void Purge()
    {
        RemoveAll();
        m_FirstFree = InvalidIndex();
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }

    void PurgeAndDeleteElements()
    {
        for (I i = FirstInorder(); i != InvalidIndex(); i = NextInorder(i)) {
            delete m_Elements[i].m_Data.elem;
        }
        Purge();
    }

    uint64_t m_LessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;
};

template void CUtlRBTreePurgeStrings<RBTreeMapPair_t<uint64_t, RBTreeStringRecord48_t*>>::PurgeAndDeleteElements();
