#pragma once
// src: public Source SDK tier1/utlrbtree.h FindInsertionPosition, InsertAt and Insert; the mode is ERBTreeInsertBehavior of the public hl2sdk
// (dota branch). The declaration of Insert and its evidence are in utlrbtree.h; the body is kept apart so that the users of that header keep
// their calls. Differences from the public texts, all from server.dll:0x7706e0:
// - the search stops at an equal key, unless mode 1 asks for no such test;
// - mode 0 inserts to the right of the equal key at once, by a second call of NewNode.
// This text leaves the search loop before it inserts at an equal key (server.dll:0x8cb1b0); InsertAllowDuplicates in utlrbtree_insert.h inserts
// from inside the loop (server.dll:0x1f0430). Neither text gives the shipped code of the other function.
#include "utlrbtree.h"

// The two members of the public class that utlrbtree.h does not declare. They have to be members: as functions that take the tree by reference
// they give another operand order in server.dll:0x8cb1b0 and client.dll:0x883d90.
template <class T, class I, typename L, class M>
struct CUtlRBTreeInsertOps : CUtlRBTree<T, I, L, M> {
    I InsertAt(I parent, bool leftchild, const T& insert) {
        I newNode = this->NewNode(&insert);
        this->LinkToParent(newNode, parent, leftchild);
        this->InsertRebalance(newNode);
        ++this->m_NumElements;
        return newNode;
    }

    void FindInsertionPosition(const T& insert, bool bCheckForDuplicates, I& parent, bool& leftchild, bool& bIsDuplicate) {
        I current = this->m_Root;
        parent = this->InvalidIndex();
        leftchild = false;
        bIsDuplicate = false;
        while (current != this->InvalidIndex()) {
            parent = current;
            if (this->m_LessFunc(insert, this->Element(current))) {
                leftchild = true;
                current = this->LeftChild(current);
            } else if (!bCheckForDuplicates || this->m_LessFunc(this->Element(current), insert)) {
                leftchild = false;
                current = this->RightChild(current);
            } else {
                bIsDuplicate = true;
                return;
            }
        }
    }
};

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::Insert(const T& insert, int nMode) {
    CUtlRBTreeInsertOps<T, I, L, M>* self = static_cast<CUtlRBTreeInsertOps<T, I, L, M>*>(this);
    I parent = InvalidIndex();
    bool leftchild = false;
    bool bIsDuplicate = false;
    self->FindInsertionPosition(insert, nMode != 1, parent, leftchild, bIsDuplicate);
    if (bIsDuplicate) {
        if (nMode == 2) {
            Element(parent) = insert;
            return parent;
        }
        if (nMode == 0) {
            return self->InsertAt(parent, false, insert);
        }
        return parent;
    }
    return self->InsertAt(parent, leftchild, insert);
}
