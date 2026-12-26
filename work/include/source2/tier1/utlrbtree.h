#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`; RTTI CUtlRBTree<T,I,L,M>, UtlRBTreeNode_t<T,I>, UtlRBTreeLinks_t<I>
#include "utlmemory.h"

template <class I>
struct UtlRBTreeLinks_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct UtlRBTreeNode_t : public UtlRBTreeLinks_t<I> {
    T m_Data;
};

template <class T, class I = unsigned short, typename L = bool (*)(const T&, const T&), class M = CUtlMemory<UtlRBTreeNode_t<T, I>, I> >
class CUtlRBTree {
public:
    typedef T KeyType_t;
    typedef T ElemType_t;
    typedef I IndexType_t;
    typedef UtlRBTreeNode_t<T, I> Node_t;
    typedef UtlRBTreeLinks_t<I> Links_t;
    typedef L LessFunc_t;
    enum NodeColor_t { RED = 0, BLACK };

    // src: public SDK tier1/utlrbtree.h constructors / destructor (hs3 2026-11-29; p9's and leg1's REQUESTs). The
    //      member-initialiser order is the SDK's; evidence of the stores: client.dll:0x1992e0 builds an
    //      unsigned-short-indexed map member inline (less function, memory 0 / 0, `mov dword [..+0x18],0xffff` = root
    //      0xffff + count 0, `mov dword [..+0x1c],-1` = first free + last alloc, element base 0); client.dll:0x19f170.
#ifdef SOURCE2_UTLRBTREE_LEGACY_TRIVIAL
    // Sources written against the old constructor-less tree (they fill or purge the tree by hand, or derive a
    // stand-in with its own destructor) keep that form with this switch: work/notes/legacy-header-users.md.
    CUtlRBTree() {}
#else
    CUtlRBTree(int growSize = 0, int initSize = 0, const LessFunc_t& lessfunc = 0)
        : m_LessFunc(lessfunc),
          m_Elements(growSize, initSize),
          m_Root(InvalidIndex()),
          m_NumElements(0),
          m_FirstFree(InvalidIndex()),
          m_LastAlloc(m_Elements.InvalidIterator())
    {
        ResetDbgInfo();
    }
    explicit CUtlRBTree(const LessFunc_t& lessfunc)
        : m_LessFunc(lessfunc),
          m_Elements(0, 0),
          m_Root(InvalidIndex()),
          m_NumElements(0),
          m_FirstFree(InvalidIndex()),
          m_LastAlloc(m_Elements.InvalidIterator())
    {
        ResetDbgInfo();
    }
    ~CUtlRBTree() { Purge(); }
#endif

    // src: public SDK
    void Purge();
    // The name is from the public SDK, the body is NOT: all public texts store the function when none is set and look at the count
    // only for an assertion. Shipped code tests the count, then stores: server.dll:0x9a137 (CUtlMap<int, CPlayerAchievementState*>),
    // client.dll:0x2cf191 (CUtlMap<SpawnGroupHandle_t, ClientSpawnGroupEntry_t*>), client.dll:0x8124b3 (soundscapes by spawn group).
    // guess: that this test stands in this member. The reason: written in the constructor, it is removed at server.dll:0x9a137.
    void SetLessFunc(const LessFunc_t& func) {
        if (Count() <= 1)
            m_LessFunc = func;
    }
    void ResetDbgInfo() { m_pElements = (Node_t*)m_Elements.Base(); }

    // Element access / navigation
    T& Element(I i) { return m_Elements[i].m_Data; }
    const T& Element(I i) const { return m_Elements[i].m_Data; }
    T& operator[](I i) { return Element(i); }
    unsigned int Count() const { return m_NumElements; }
    // src: public SDK tier1/utlrbtree.h MaxElement (max "size" of the tree = allocated nodes)
    I MaxElement() const { return (I)m_Elements.NumAllocated(); }
    I Root() const { return m_Root; }
    static I InvalidIndex() { return (I)~0; }
    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        // public SDK: don't read values that have been allocated, but not constructed
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }
    I Parent(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Parent : InvalidIndex(); }
    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    I RightChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Right : InvalidIndex(); }

    // Index of the node holding the smallest / next key
    I FirstInorder() const;
    I NextInorder(I i) const;
    I PrevInorder(I i) const;

    // Search
    I Find(const T& search) const;

    // Removal
    void RemoveAt(I i);
    bool Remove(const T& search);
    void RemoveAll();
    void FreeNode(I i);

    // Tree surgery
    void LinkToParent(I i, I parent, bool bLeft);
    void Unlink(I elem);
    // Declared only: with a visible body CEconItemSchema::GetHandleForTag (client.dll:0x911ee0, server.dll:0x9b96c0) expands
    // the call that the shipped code makes.
    // src: server.dll:0x7706e0 (the mode arrives in r8d, all three values are tested; the public SDK has no mode);
    //      server.dll:0xb46480 expands mode 0, second NewNode call for an equal key at 0xb4660c; mac552 server 0x4a5510.
    // guess: nMode and the meaning of its values: 0 = insert to the right of an equal key, 1 = no test for an equal key,
    // 2 = overwrite the equal element.
    I Insert(const T& insert, int nMode = 0);
    // src: guess - client.dll:0x087530 inserts even on equal keys (+0xd5).
    // Windows specialization with insertion mode folded into the callee.
    // src: guess - server.dll 0xbee390 tests the insertion mode in r8d.
    enum InsertMode_t { InsertDuplicate = 0, InsertMulti = 1, ReplaceExisting = 2, KeepExisting = 3 };
    I Insert(const T& value, InsertMode_t mode);
    I InsertAllowDuplicates(const T& value);
    // src: public SDK tier1/utlrbtree.h; client.dll:0xb8ade0
    I InsertIfNotFound(const T& insert);
    void InsertRebalance(I elem);
    void RemoveRebalance(I elem);
    void RotateLeft(I i);
    void RotateRight(I i);

    // Allocation
    I NewNode(const T* pCopyFrom);

    NodeColor_t Color(I i) const { return (i != InvalidIndex()) ? (NodeColor_t)m_Elements[i].m_Tag : BLACK; }
    bool IsRed(I i) const { return Color(i) == RED; }
    bool IsBlack(I i) const { return Color(i) == BLACK; }
    Links_t& Links(I i) { return m_Elements[i]; }
    void SetParent(I i, I parent) { Links(i).m_Parent = parent; }
    void SetLeftChild(I i, I child) { Links(i).m_Left = child; }
    void SetRightChild(I i, I child) { Links(i).m_Right = child; }
    void SetColor(I i, NodeColor_t c) { Links(i).m_Tag = (I)c; }
    bool IsRoot(I i) const { return i == m_Root; }
    bool IsLeftChild(I i) const { return LeftChild(Parent(i)) == i; }
    bool IsRightChild(I i) const { return RightChild(Parent(i)) == i; }

    L m_LessFunc;
    M m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename M::Iterator_t m_LastAlloc;
    Node_t* m_pElements;
};

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::NewNode(const T* pCopyFrom) {
    I elem;
    if (m_FirstFree == InvalidIndex()) {
        typename M::Iterator_t it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
        if (!m_Elements.IsValidIterator(it)) {
            m_Elements.Grow();
            it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
            if (!m_Elements.IsValidIterator(it)) {
                UTL_ERROR(TIER1_PATH "utlrbtree.h", 0x322, __FUNCTION__, "CUtlRBTree overflow with %u elements!\n", (unsigned int)Count());
            }
        }
        m_LastAlloc = it;
        elem = m_Elements.GetIndex(it);
    } else {
        elem = m_FirstFree;
        m_FirstFree = m_Elements[m_FirstFree].m_Right;
    }

    if (pCopyFrom) {
        CopyConstruct(&Element(elem), *pCopyFrom);
    } else {
        Construct(&Element(elem));
    }
    m_pElements = m_Elements.Base();
    return elem;
}

// src: public SDK tier1/utlrbtree.h Purge
template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::Purge() {
    RemoveAll();
    m_FirstFree = InvalidIndex();
    m_Elements.Purge();
    m_LastAlloc = m_Elements.InvalidIterator();
}

// src: public SDK tier1/utlrbtree.h RemoveAll; server.dll:0x1f3560
template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::RemoveAll() {
    // Invoke the destructor on every valid element (skip those already on the free list)
    if (m_LastAlloc == m_Elements.InvalidIterator()) {
        return;
    }
    for (typename M::Iterator_t it = m_Elements.First(); it != m_Elements.InvalidIterator(); it = m_Elements.Next(it)) {
        I i = m_Elements.GetIndex(it);
        if (IsValidIndex(i)) {
            Destruct(&Element(i));
            SetRightChild(i, m_FirstFree);
            SetLeftChild(i, i);
            m_FirstFree = i;
        }
        if (it == m_LastAlloc) {
            break;
        }
    }
    m_Root = InvalidIndex();
    m_NumElements = 0;
}

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::FreeNode(I i) {
    Destruct(&Element(i));
    SetLeftChild(i, i);
    SetRightChild(i, m_FirstFree);
    m_FirstFree = i;
}

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::RemoveAt(I elem) {
    if (elem != InvalidIndex()) {
        Unlink(elem);
        FreeNode(elem);
        // src: public SDK tier1/utlrbtree.h RemoveAt; client.dll:0x80865d (`add word [map+0x1a],0xffff`)
        --m_NumElements;
    }
}

template <class T, class I, typename L, class M>
bool CUtlRBTree<T, I, L, M>::Remove(const T& search) {
    I node = Find(search);
    if (node != InvalidIndex()) {
        RemoveAt(node);
        return true;
    }
    return false;
}

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::Find(const T& search) const {
    I current = m_Root;
    while (current != InvalidIndex()) {
        if (m_LessFunc(search, Element(current)))
            current = LeftChild(current);
        else if (m_LessFunc(Element(current), search))
            current = RightChild(current);
        else
            break;
    }
    return current;
}

// FirstInorder and NextInorder: bodies of the public Source SDK 2013 tier1/utlrbtree.h. The child is kept in a local; with the
// text of the other public trees (accessor called twice) the 16-bit walk gets other registers, e.g. in client.dll:0x8e5aa0.
template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::FirstInorder() const {
    I i = m_Root;
    I left;
    while ((left = LeftChild(i)) != InvalidIndex())
        i = left;
    return i;
}

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::NextInorder(I i) const {
    // Don't go into an infinite loop if it's a bad index
    if (!IsValidIndex(i))
        return InvalidIndex();

    I right;
    if ((right = RightChild(i)) != InvalidIndex()) {
        i = right;
        I left;
        while ((left = LeftChild(i)) != InvalidIndex())
            i = left;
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

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::LinkToParent(I i, I parent, bool isLeft) {
    Links_t& elem = Links(i);
    elem.m_Parent = parent;
    elem.m_Left = elem.m_Right = InvalidIndex();
    elem.m_Tag = RED;
    if (parent != InvalidIndex()) {
        if (isLeft)
            Links(parent).m_Left = i;
        else
            Links(parent).m_Right = i;
    } else {
        m_Root = i;
    }
}

// src: public SDK tier1/utlrbtree.h InsertIfNotFound; client.dll:0xb8ade0
template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertIfNotFound(const T& insert) {
    I current = m_Root;
    I parent = InvalidIndex();
    bool leftchild = false;
    while (current != InvalidIndex()) {
        parent = current;
        if (m_LessFunc(insert, Element(current))) {
            leftchild = true;
            current = LeftChild(current);
        } else if (m_LessFunc(Element(current), insert)) {
            leftchild = false;
            current = RightChild(current);
        } else {
            // Match found, no insertion
            return InvalidIndex();
        }
    }

    I newNode = NewNode(&insert);
    LinkToParent(newNode, parent, leftchild);
    InsertRebalance(newNode);
    ++m_NumElements;
    return newNode;
}

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::RotateLeft(I elem) {
    I rightchild = RightChild(elem);
    SetRightChild(elem, LeftChild(rightchild));
    if (LeftChild(rightchild) != InvalidIndex())
        SetParent(LeftChild(rightchild), elem);
    if (rightchild != InvalidIndex())
        SetParent(rightchild, Parent(elem));
    if (!IsRoot(elem)) {
        if (IsLeftChild(elem))
            SetLeftChild(Parent(elem), rightchild);
        else
            SetRightChild(Parent(elem), rightchild);
    } else {
        m_Root = rightchild;
    }
    SetLeftChild(rightchild, elem);
    if (elem != InvalidIndex())
        SetParent(elem, rightchild);
}

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::RotateRight(I elem) {
    I leftchild = LeftChild(elem);
    SetLeftChild(elem, RightChild(leftchild));
    if (RightChild(leftchild) != InvalidIndex())
        SetParent(RightChild(leftchild), elem);
    if (leftchild != InvalidIndex())
        SetParent(leftchild, Parent(elem));
    if (!IsRoot(elem)) {
        if (IsRightChild(elem))
            SetRightChild(Parent(elem), leftchild);
        else
            SetLeftChild(Parent(elem), leftchild);
    } else {
        m_Root = leftchild;
    }
    SetRightChild(leftchild, elem);
    if (elem != InvalidIndex())
        SetParent(elem, leftchild);
}

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::InsertRebalance(I elem) {
    while (!IsRoot(elem) && (Color(Parent(elem)) == RED)) {
        I parent = Parent(elem);
        I grandparent = Parent(parent);

        if (IsLeftChild(parent)) {
            I uncle = RightChild(grandparent);
            if (IsRed(uncle)) {
                SetColor(parent, BLACK);
                SetColor(uncle, BLACK);
                SetColor(grandparent, RED);
                elem = grandparent;
            } else {
                if (IsRightChild(elem)) {
                    elem = parent;
                    RotateLeft(elem);
                    parent = Parent(elem);
                    grandparent = Parent(parent);
                }
                SetColor(parent, BLACK);
                SetColor(grandparent, RED);
                RotateRight(grandparent);
            }
        } else {
            I uncle = LeftChild(grandparent);
            if (IsRed(uncle)) {
                SetColor(parent, BLACK);
                SetColor(uncle, BLACK);
                SetColor(grandparent, RED);
                elem = grandparent;
            } else {
                if (IsLeftChild(elem)) {
                    elem = parent;
                    RotateRight(elem);
                    parent = Parent(elem);
                    grandparent = Parent(parent);
                }
                SetColor(parent, BLACK);
                SetColor(grandparent, RED);
                RotateLeft(grandparent);
            }
        }
    }
    SetColor(m_Root, BLACK);
}

// Rebalance the tree after a deletion (public Source SDK tier1/utlrbtree.h body; byte-identical on 14.29.30148 /Ob3:
// server.dll:0x09b0b0, client.dll:0x2eb460, host.dll:0x1e0260 and the other index / stride instantiations)
template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::RemoveRebalance(I elem) {
    while (elem != m_Root && IsBlack(elem)) {
        I parent = Parent(elem);

        // If elem is the left child of the parent
        if (elem == LeftChild(parent)) {
            // Get our sibling
            I sibling = RightChild(parent);
            if (IsRed(sibling)) {
                SetColor(sibling, BLACK);
                SetColor(parent, RED);
                RotateLeft(parent);

                // We may have a new parent now
                parent = Parent(elem);
                sibling = RightChild(parent);
            }
            if ((IsBlack(LeftChild(sibling))) && (IsBlack(RightChild(sibling)))) {
                if (sibling != InvalidIndex())
                    SetColor(sibling, RED);
                elem = parent;
            } else {
                if (IsBlack(RightChild(sibling))) {
                    SetColor(LeftChild(sibling), BLACK);
                    SetColor(sibling, RED);
                    RotateRight(sibling);

                    // rotation may have changed this
                    parent = Parent(elem);
                    sibling = RightChild(parent);
                }
                SetColor(sibling, Color(parent));
                SetColor(parent, BLACK);
                SetColor(RightChild(sibling), BLACK);
                RotateLeft(parent);
                elem = m_Root;
            }
        } else {
            // Elem is the right child of the parent
            I sibling = LeftChild(parent);
            if (IsRed(sibling)) {
                SetColor(sibling, BLACK);
                SetColor(parent, RED);
                RotateRight(parent);

                // We may have a new parent now
                parent = Parent(elem);
                sibling = LeftChild(parent);
            }
            if ((IsBlack(RightChild(sibling))) && (IsBlack(LeftChild(sibling)))) {
                if (sibling != InvalidIndex())
                    SetColor(sibling, RED);
                elem = parent;
            } else {
                if (IsBlack(LeftChild(sibling))) {
                    SetColor(RightChild(sibling), BLACK);
                    SetColor(sibling, RED);
                    RotateLeft(sibling);

                    // rotation may have changed this
                    parent = Parent(elem);
                    sibling = LeftChild(parent);
                }
                SetColor(sibling, Color(parent));
                SetColor(parent, BLACK);
                SetColor(LeftChild(sibling), BLACK);
                RotateRight(parent);
                elem = m_Root;
            }
        }
    }
    SetColor(elem, BLACK);
}

template <class T, class I, typename L, class M>
void CUtlRBTree<T, I, L, M>::Unlink(I elem) {
    if (elem != InvalidIndex()) {
        I x, y;
        if ((LeftChild(elem) == InvalidIndex()) || (RightChild(elem) == InvalidIndex())) {
            y = elem;
        } else {
            y = RightChild(elem);
            while (LeftChild(y) != InvalidIndex())
                y = LeftChild(y);
        }

        if (LeftChild(y) != InvalidIndex())
            x = LeftChild(y);
        else
            x = RightChild(y);

        if (x != InvalidIndex())
            SetParent(x, Parent(y));
        if (!IsRoot(y)) {
            if (IsLeftChild(y))
                SetLeftChild(Parent(y), x);
            else
                SetRightChild(Parent(y), x);
        } else {
            m_Root = x;
        }

        NodeColor_t ycolor = Color(y);
        if (y != elem) {
            SetParent(y, Parent(elem));
            SetRightChild(y, RightChild(elem));
            SetLeftChild(y, LeftChild(elem));

            if (!IsRoot(elem)) {
                if (IsLeftChild(elem))
                    SetLeftChild(Parent(elem), y);
                else
                    SetRightChild(Parent(elem), y);
            } else {
                m_Root = y;
            }

            if (LeftChild(y) != InvalidIndex())
                SetParent(LeftChild(y), y);
            if (RightChild(y) != InvalidIndex())
                SetParent(RightChild(y), y);

            SetColor(y, Color(elem));
        }

        if ((x != InvalidIndex()) && (ycolor == BLACK))
            RemoveRebalance(x);
    }
}
