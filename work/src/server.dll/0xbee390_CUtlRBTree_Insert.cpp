// src: guess - CUtlRBTree<uint64_t, int, LessFunc>::Insert with duplicate-handling mode
//      server.dll:0xbee390 / client.dll:0xc07b80 (408 B x 2 = +816 B, unchained)
// Canonical recipe: tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stdint.h>

enum RBTreeInsertMode_t {
    RBTREE_INSERT_ALLOW_DUP_IF_EQUAL = 0,
    RBTREE_INSERT_ALLOW_DUP = 1,
    RBTREE_INSERT_REPLACE_DUP = 2,
};

struct RBTreeNode64_t {
    int m_Left;
    int m_Right;
    int m_Parent;
    int m_Tag;
    uint64_t m_Data;
};
static_assert(sizeof(RBTreeNode64_t) == 0x18, "RBTreeNode64_t size");

struct CUtlRBTree64 {
    bool (*m_LessFunc)(const uint64_t&, const uint64_t&);
    RBTreeNode64_t* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
    int m_Root;
    int m_NumElements;

    int NewNode(const uint64_t& val);
    void InsertRebalance(int elem);

    int LeftChild(int i) const { return (i != -1) ? m_pMemory[i].m_Left : -1; }
    int RightChild(int i) const { return (i != -1) ? m_pMemory[i].m_Right : -1; }

    void SetLeftChild(int i, int c) { m_pMemory[i].m_Left = c; }
    void SetRightChild(int i, int c) { m_pMemory[i].m_Right = c; }
    void SetParent(int i, int p) { m_pMemory[i].m_Parent = p; }
    void SetColor(int i, int col) { m_pMemory[i].m_Tag = col; }

    int InsertAt(int parent, bool leftchild, const uint64_t& insert) {
        int newNode = NewNode(insert);
        RBTreeNode64_t& node = m_pMemory[newNode];
        node.m_Parent = parent;
        node.m_Left = -1;
        node.m_Right = -1;
        node.m_Tag = 0;
        if (parent != -1) {
            RBTreeNode64_t& p = m_pMemory[parent];
            if (leftchild) {
                p.m_Left = newNode;
            } else {
                p.m_Right = newNode;
            }
        } else {
            m_Root = newNode;
        }
        InsertRebalance(newNode);
        ++m_NumElements;
        return newNode;
    }

    int Insert(const uint64_t& insert, int nMode);
};

int CUtlRBTree64::Insert(const uint64_t& insert, int nMode) {
    int current = m_Root;
    bool leftchild = false;
    int parent = -1;

    while (current != -1) {
        parent = current;
        if (m_LessFunc(insert, m_pMemory[current].m_Data)) {
            leftchild = true;
            current = m_pMemory[current].m_Left;
        } else if (nMode == RBTREE_INSERT_ALLOW_DUP ||
                   m_LessFunc(m_pMemory[current].m_Data, insert)) {
            leftchild = false;
            current = m_pMemory[current].m_Right;
        } else {
            if (nMode == RBTREE_INSERT_REPLACE_DUP) {
                m_pMemory[current].m_Data = insert;
                return current;
            }
            if (nMode == RBTREE_INSERT_ALLOW_DUP_IF_EQUAL) {
                int newNode = NewNode(insert);
                RBTreeNode64_t& node = m_pMemory[newNode];
                node.m_Parent = current;
                node.m_Left = -1;
                node.m_Right = -1;
                node.m_Tag = 0;
                if (current != -1) {
                    SetRightChild(current, newNode);
                } else {
                    m_Root = newNode;
                }
                InsertRebalance(newNode);
                ++m_NumElements;
                return newNode;
            }
            return current;
        }
    }

    return InsertAt(parent, leftchild, insert);
}
