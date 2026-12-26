// src: str (utlrbtree.h), callee client.dll:0x1b77a0 (CUtlRBTree<CUtlMap<int, Vector>::Node_t>::NewNode)
//      and client.dll:0x1b8040 (InsertRebalance); client.dll:0x1b61e0 (378 B).
// Reconstructed CUtlRBTree::InsertAllowDuplicates for CUtlMap<int, Vector, unsigned short>.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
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

using IntVectorMap_t = CUtlMap<int, Vector, unsigned short>;
using IntVectorTree_t = CUtlRBTree<
    IntVectorMap_t::Node_t,
    unsigned short,
    IntVectorMap_t::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<IntVectorMap_t::Node_t, unsigned short>, unsigned short> >;
static_assert(sizeof(UtlRBTreeNode_t<IntVectorMap_t::Node_t, unsigned short>) == 24, "IntVectorTree_t node size");

template unsigned short IntVectorTree_t::InsertAllowDuplicates(const IntVectorMap_t::Node_t&);
