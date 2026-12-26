// src: Source 2 tier1/utlrbtree.h (client.dll:0x12d190 RotateLeft, 0x12d2d0 RotateRight, 0x12b5a0 InsertRebalance on static tree, LTCG constant-propagated `this`)
// client.dll:0x12b5a0..0x12b996 (1,014 B, 4 twins: 0x12b5a0, 0x12b9b0, 0x12c730, 0x5d6b50)
// Also out-of-line helpers: RotateRight (client.dll:0x12d2d0, 315 B, 4 twins), RotateLeft (client.dll:0x12d190, 314 B, 4 twins)
// Authentic Valve Source 2 tier1/utlrbtree.h CUtlRBTree<T, I>::InsertRebalance(I elem).

#include <stdint.h>
#include <stddef.h>

template <class T, class I = int>
struct CUtlMemory {
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
};

template <class T, class I = int>
class CUtlRBTree {
public:
    typedef bool (*LessFunc_t)(const T&, const T&);

    enum NodeColor_t {
        RED = 0,
        BLACK
    };

    struct Links_t {
        I m_Left;
        I m_Right;
        I m_Parent;
        I m_Tag;
    };

    struct Node_t : public Links_t {
        T m_Data;
    };

    static I InvalidIndex() { return (I)~0; }

    Links_t& Links(I i) { return m_Elements[i]; }
    const Links_t& Links(I i) const { return m_Elements[i]; }

    I LeftChild(I i) const { return (i != InvalidIndex()) ? Links(i).m_Left : InvalidIndex(); }
    I RightChild(I i) const { return (i != InvalidIndex()) ? Links(i).m_Right : InvalidIndex(); }
    I Parent(I i) const { return (i != InvalidIndex()) ? Links(i).m_Parent : InvalidIndex(); }

    bool IsLeftChild(I i) const { return LeftChild(Parent(i)) == i; }
    bool IsRightChild(I i) const { return RightChild(Parent(i)) == i; }
    bool IsRoot(I i) const { return i == m_Root; }

    NodeColor_t Color(I i) const { return (i != InvalidIndex()) ? (NodeColor_t)Links(i).m_Tag : BLACK; }
    bool IsRed(I i) const { return Color(i) == RED; }
    bool IsBlack(I i) const { return Color(i) == BLACK; }

    void SetLeftChild(I i, I l) { Links(i).m_Left = l; }
    void SetRightChild(I i, I r) { Links(i).m_Right = r; }
    void SetParent(I i, I p) { Links(i).m_Parent = p; }
    void SetColor(I i, NodeColor_t c) { Links(i).m_Tag = (I)c; }

    void RotateLeft(I elem);
    void RotateRight(I elem);
    void InsertRebalance(I elem);
    void RemoveRebalance(I elem);

    LessFunc_t m_LessFunc;
    CUtlMemory<Node_t, I> m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    I m_LastAlloc;
    Node_t* m_pElements;
};

template <class T, class I>
void CUtlRBTree<T, I>::RotateLeft(I elem) {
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

template <class T, class I>
void CUtlRBTree<T, I>::RotateRight(I elem) {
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

template <class T, class I>
void CUtlRBTree<T, I>::InsertRebalance(I elem) {
    while (!IsRoot(elem) && (Color(Parent(elem)) == RED)) {
        I parent = Parent(elem);
        I grandparent = Parent(parent);

        if (IsLeftChild(parent)) {
            I uncle = RightChild(grandparent);
            if (Color(uncle) == RED) {
                SetColor(parent, BLACK);
                SetColor(uncle, BLACK);
                SetColor(grandparent, RED);
                elem = grandparent;
            } else {
                if (IsRightChild(elem)) {
                    elem = parent;
                    RotateLeft(elem);
                }
                SetColor(Parent(elem), BLACK);
                SetColor(Parent(Parent(elem)), RED);
                RotateRight(Parent(Parent(elem)));
            }
        } else {
            I uncle = LeftChild(grandparent);
            if (Color(uncle) == RED) {
                SetColor(parent, BLACK);
                SetColor(uncle, BLACK);
                SetColor(grandparent, RED);
                elem = grandparent;
            } else {
                if (IsLeftChild(elem)) {
                    elem = parent;
                    RotateRight(elem);
                }
                SetColor(Parent(elem), BLACK);
                SetColor(Parent(Parent(elem)), RED);
                RotateLeft(Parent(Parent(elem)));
            }
        }
    }
    SetColor(m_Root, BLACK);
}

template <class T, class I>
void CUtlRBTree<T, I>::RemoveRebalance(I elem) {
    while (elem != m_Root && IsBlack(elem)) {
        I parent = Parent(elem);
        if (elem == LeftChild(parent)) {
            I sibling = RightChild(parent);
            if (IsRed(sibling)) {
                SetColor(sibling, BLACK);
                SetColor(parent, RED);
                RotateLeft(parent);
                sibling = RightChild(parent);
            }
            if (IsBlack(LeftChild(sibling)) && IsBlack(RightChild(sibling))) {
                SetColor(sibling, RED);
                elem = parent;
            } else {
                if (IsBlack(RightChild(sibling))) {
                    SetColor(LeftChild(sibling), BLACK);
                    SetColor(sibling, RED);
                    RotateRight(sibling);
                    sibling = RightChild(parent);
                }
                SetColor(sibling, Color(parent));
                SetColor(parent, BLACK);
                SetColor(RightChild(sibling), BLACK);
                RotateLeft(parent);
                elem = m_Root;
            }
        } else {
            I sibling = LeftChild(parent);
            if (IsRed(sibling)) {
                SetColor(sibling, BLACK);
                SetColor(parent, RED);
                RotateRight(parent);
                sibling = LeftChild(parent);
            }
            if (IsBlack(RightChild(sibling)) && IsBlack(LeftChild(sibling))) {
                SetColor(sibling, RED);
                elem = parent;
            } else {
                if (IsBlack(LeftChild(sibling))) {
                    SetColor(RightChild(sibling), BLACK);
                    SetColor(sibling, RED);
                    RotateLeft(sibling);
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

struct Entry16 {
    void* m_pKey;
    void* m_pValue;
};
static_assert(sizeof(CUtlRBTree<Entry16, int>::Node_t) == 32, "32-byte node stride (shl 5)");

static CUtlRBTree<Entry16, int> g_Tree;

extern "C" {
__declspec(dllexport) void TestInsertRebalanceA(int elem) {
    g_Tree.InsertRebalance(elem);
}
__declspec(dllexport) void TestInsertRebalanceB(int elem) {
    g_Tree.InsertRebalance(elem);
}
__declspec(dllexport) void TestRemoveRebalance(int elem) {
    g_Tree.RemoveRebalance(elem);
}
}
