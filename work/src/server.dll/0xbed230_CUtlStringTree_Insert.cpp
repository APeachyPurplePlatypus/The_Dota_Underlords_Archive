// src: guess - CUtlRBTree pointer wrapper inserting an 8-byte key via InsertAllowDuplicates (tier1/utlsymbol.cpp neighborhood, server.dll:0xbed230)
#include "source2/tier1/utlrbtree_insert.h"

class CUtlStringTreeOwner {
public:
    typedef CUtlRBTree<const char*, int> Tree_t;

    void InsertKey(const char* pKey);

    Tree_t* m_pTree; // +0x00
};

// server.dll:0xbed230 (322 B)
void CUtlStringTreeOwner::InsertKey(const char* pKey) {
    const char* insert = pKey;
    Tree_t* pTree = m_pTree;
    int current = pTree->m_Root;
    int parent = Tree_t::InvalidIndex();
    bool leftchild = false;
    while (current != Tree_t::InvalidIndex()) {
        parent = current;
        if (pTree->m_LessFunc(insert, pTree->Element(current))) {
            leftchild = true;
            current = pTree->LeftChild(current);
        } else if (pTree->m_LessFunc(pTree->Element(current), insert)) {
            leftchild = false;
            current = pTree->RightChild(current);
        } else {
            RBTree_InsertAt(*pTree, parent, false, insert);
            return;
        }
    }
    RBTree_InsertAt(*pTree, parent, leftchild, insert);
}
