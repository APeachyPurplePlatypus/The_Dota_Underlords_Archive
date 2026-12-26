#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`;
//      server.dll:0x7706e0 (non-LTCG 3-mode Insert), server.dll:0x907170 / host.dll:0x1ecbe0 /
//      client.dll:0x835b50 / client.dll:0x835150 (/GL /LTCG mode-0 constant-propagated Insert).
// Extension view adding Valve's FindInsertionPosition / InsertAt / Insert(insert, nMode) member
// bodies on top of frozen source2/tier1/utlrbtree.h without modifying the shared header (keeping
// Insert out-of-line for CEconItemSchema::GetHandleForTag and avoiding header-closure churn).

#include "source2/tier1/utlrbtree.h"

template <class T, class I = unsigned short, typename L = bool (*)(const T&, const T&),
          class M = CUtlMemory<UtlRBTreeNode_t<T, I>, I> >
class CUtlRBTreeInsertable : public CUtlRBTree<T, I, L, M> {
public:
    typedef CUtlRBTree<T, I, L, M> Base;
    using Base::InvalidIndex;
    using Base::Element;
    using Base::LeftChild;
    using Base::RightChild;
    using Base::NewNode;
    using Base::LinkToParent;
    using Base::InsertRebalance;
    using Base::m_LessFunc;
    using Base::m_Root;
    using Base::m_NumElements;

    I InsertAt(I parent, bool leftchild, const T& insert) {
        I newNode = NewNode(&insert);
        LinkToParent(newNode, parent, leftchild);
        InsertRebalance(newNode);
        ++m_NumElements;
        return newNode;
    }

    bool FindInsertionPosition(const T& insert, bool bCheckForDuplicates, I& parent, bool& leftchild, bool& bIsDuplicate) {
        I current = m_Root;
        parent = InvalidIndex();
        leftchild = false;
        bIsDuplicate = false;
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(insert, Element(current))) {
                leftchild = true;
                current = LeftChild(current);
            } else if (!bCheckForDuplicates || m_LessFunc(Element(current), insert)) {
                leftchild = false;
                current = RightChild(current);
            } else {
                bIsDuplicate = true;
                return false;
            }
        }
        return true;
    }

    I Insert(const T& insert, int nMode = 0) {
        I parent = InvalidIndex();
        bool leftchild = false;
        bool bIsDuplicate = false;
        FindInsertionPosition(insert, nMode != 1, parent, leftchild, bIsDuplicate);
        if (bIsDuplicate) {
            if (nMode == 2) {
                Element(parent) = insert;
                return parent;
            }
            if (nMode == 0) {
                return InsertAt(parent, false, insert);
            }
            return parent;
        }
        return InsertAt(parent, leftchild, insert);
    }
};
