// src: str (utlrbtree.h), caller client.dll:0x2b77d6 (CPhysicsGameSystem neighborhood),
//      callees 0x2eb910 (NewNode) and 0x2f18e0 (InsertRebalance); client.dll:0x2d2160 (384 B).
// Reconstructed CUtlRBTree::InsertAllowDuplicates for 96-byte 16B-aligned node map (80B Node_t with CTransform).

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

struct alignas(16) PhysicsTransform_t {
    float m_vPosition[4];
    float m_qOrientation[4];
};
static_assert(sizeof(PhysicsTransform_t) == 32, "PhysicsTransform_t size");

struct alignas(16) PhysicsAggregateEntry_t {
    void* m_pResourceBinding;
    void* m_pWorldHandle;
    bool m_bEnabled;
    void* m_pBodyData;
    PhysicsTransform_t m_Transform;
};
static_assert(sizeof(PhysicsAggregateEntry_t) == 64, "PhysicsAggregateEntry_t size");

using PhysicsAggregateMap_t = CUtlMap<uint64_t, PhysicsAggregateEntry_t, unsigned short>;
using PhysicsAggregateTree_t = CUtlRBTree<
    PhysicsAggregateMap_t::Node_t,
    unsigned short,
    PhysicsAggregateMap_t::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<PhysicsAggregateMap_t::Node_t, unsigned short>, unsigned short> >;
static_assert(sizeof(UtlRBTreeNode_t<PhysicsAggregateMap_t::Node_t, unsigned short>) == 96, "PhysicsAggregateTree_t node size");

template unsigned short PhysicsAggregateTree_t::InsertAllowDuplicates(const PhysicsAggregateMap_t::Node_t&);
