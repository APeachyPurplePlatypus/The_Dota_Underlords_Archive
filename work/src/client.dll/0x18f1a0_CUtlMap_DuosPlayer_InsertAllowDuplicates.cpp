// src: str (utlrbtree.h), caller client.dll:0x173230 (CDAC_UI_Leaderboard_Duos),
//      callees 0x1925f0 (NewNode) and 0x0c0580 (InsertRebalance); client.dll:0x18f1a0 (365 B).
// Reconstructed CUtlRBTree::InsertAllowDuplicates for 16-byte node map (int key -> int value).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlrbtree.h"

namespace {
template <class T, class I, typename L, class M>
class CUtlRBTreeInsertHelper : public CUtlRBTree<T, I, L, M> {
public:
    using Base = CUtlRBTree<T, I, L, M>;
    I InsertAt(I parent, bool leftchild, const T& insert) {
        I newNode = this->NewNode(&insert);
        this->LinkToParent(newNode, parent, leftchild);
        this->InsertRebalance(newNode);
        ++this->m_NumElements;
        return newNode;
    }

    bool FindInsertionPosition(const T& insert, I& parent, bool& leftchild) const {
        I current = this->m_Root;
        parent = Base::InvalidIndex();
        leftchild = false;
        while (current != Base::InvalidIndex()) {
            parent = current;
            if (this->m_LessFunc(insert, this->Element(current))) {
                leftchild = true;
                current = this->LeftChild(current);
            } else if (this->m_LessFunc(this->Element(current), insert)) {
                leftchild = false;
                current = this->RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    }
};
} // namespace

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& insert) {
    auto* self = static_cast<CUtlRBTreeInsertHelper<T, I, L, M>*>(this);
    I parent = InvalidIndex();
    bool leftchild = false;
    if (!self->FindInsertionPosition(insert, parent, leftchild)) {
        return self->InsertAt(parent, false, insert);
    }
    return self->InsertAt(parent, leftchild, insert);
}

using DuosPlayerMap_t = CUtlMap<int, int, unsigned short>;
using DuosPlayerTree_t = CUtlRBTree<
    DuosPlayerMap_t::Node_t,
    unsigned short,
    DuosPlayerMap_t::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<DuosPlayerMap_t::Node_t, unsigned short>, unsigned short> >;
static_assert(sizeof(UtlRBTreeNode_t<DuosPlayerMap_t::Node_t, unsigned short>) == 16, "DuosPlayerTree_t node size");

template unsigned short DuosPlayerTree_t::InsertAllowDuplicates(const DuosPlayerMap_t::Node_t&);
