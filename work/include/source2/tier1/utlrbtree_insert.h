#pragma once
// src: public SDK tier1/utlrbtree.h InsertAt / Insert; an equal key goes to the right in a branch of its own
//      (server.dll:0x9cad02, 0x3c30e2, 0x76cd62). The declaration and its evidence are in utlrbtree.h; the body is kept apart so
//      that the users of that header keep their calls.
#include "utlrbtree.h"

template <class T, class I, typename L, class M>
inline I RBTree_InsertAt(CUtlRBTree<T, I, L, M>& tree, I parent, bool leftchild, const T& insert) {
    I newNode = tree.NewNode(&insert);
    tree.LinkToParent(newNode, parent, leftchild);
    tree.InsertRebalance(newNode);
    ++tree.m_NumElements;
    return newNode;
}

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& insert) {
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
            return RBTree_InsertAt(*this, parent, false, insert);
        }
    }
    return RBTree_InsertAt(*this, parent, leftchild, insert);
}
