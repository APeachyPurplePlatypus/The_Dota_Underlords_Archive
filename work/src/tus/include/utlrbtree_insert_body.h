#pragma once
// src: public Source SDK tier1/utlrbtree.h (FindInsertionPosition, InsertAt, Insert) with the insertion mode of server.dll:0x7706e0.
// The shared tier1/utlrbtree.h only declares Insert. Only link-time (/GL) sources include this body: there the compiler sees
// that every caller passes mode 0 and drops the argument, as in the shipped copies.
#include "source2/tier1/utlrbtree.h"

namespace {

// src: public Source SDK tier1/utlrbtree.h InsertAt / FindInsertionPosition member helpers .
template <class T, class I, typename L, class M>
struct CUtlRBTreeInsertOps : CUtlRBTree<T, I, L, M> {
    I InsertAt(I parent, bool leftchild, const T& insert) {
        I newNode = this->NewNode(&insert);
        this->LinkToParent(newNode, parent, leftchild);
        this->InsertRebalance(newNode);
        ++this->m_NumElements;
        return newNode;
    }

    bool FindInsertionPosition(const T& insert, bool bCheckForDuplicates, I& parent, bool& leftchild,
                               bool& bIsDuplicate) {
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
                return false;
            }
        }
        return true;
    }
};

} // namespace

// src: public Source SDK tier1/utlrbtree.h Insert with Source 2 insertion mode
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
