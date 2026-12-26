// src: RTTI (.?AVCSpawnGroupMgrGameSystem@@), header work/include/source2/client_spawngroup_mgr.h;
//      client.dll:0x2d26d0 (378 B) — called from CSpawnGroupMgrGameSystem::AllocateSpawnGroup (0x2c8185)
//      to insert into CUtlMap<SpawnGroupHandle_t, ClientSpawnGroupEntry_t*> m_Groups.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_spawngroup_mgr.h"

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

using SpawnGroupMap_t = CUtlMap<SpawnGroupHandle_t, ClientSpawnGroupEntry_t*>;
using SpawnGroupTree_t = CUtlRBTree<
    SpawnGroupMap_t::Node_t,
    unsigned short,
    SpawnGroupMap_t::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<SpawnGroupMap_t::Node_t, unsigned short>, unsigned short> >;
static_assert(sizeof(UtlRBTreeNode_t<SpawnGroupMap_t::Node_t, unsigned short>) == 24, "SpawnGroupTree_t node size");

template unsigned short SpawnGroupTree_t::InsertAllowDuplicates(const SpawnGroupMap_t::Node_t&);
