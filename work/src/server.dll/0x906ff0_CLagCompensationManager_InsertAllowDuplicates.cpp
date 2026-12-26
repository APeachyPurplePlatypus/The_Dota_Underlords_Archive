// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`, `Prediction`, `FrameUpdatePostEntityThink`),
//      existing instantiation (`tier1_rbtree_instantiations.cpp` NewNode @ server.dll:0x908380);
//      server.dll:0x906ff0 (378 B) — called from server.dll:0x8f82b4 to insert an EntityLagData entry;
//      calls CUtlRBTree::NewNode (server.dll:0x908380) and InsertRebalance (server.dll:0x09b560).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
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

class CBaseEntity;

template <class T>
class CHandle {
public:
    uint32_t m_Index;
    CHandle() : m_Index(0xffffffffu) {}
};

struct CLagCompensationManager {
    struct EntityLagData;
};

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };
    class CKeyLess {
    public:
        explicit CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

using EntityLagDataMap_t = CUtlMap<CHandle<CBaseEntity>, CLagCompensationManager::EntityLagData*, unsigned short>;
using EntityLagDataTree_t = CUtlRBTree<
    EntityLagDataMap_t::Node_t,
    unsigned short,
    EntityLagDataMap_t::CKeyLess,
    CUtlMemory<UtlRBTreeNode_t<EntityLagDataMap_t::Node_t, unsigned short>, unsigned short> >;

// server.dll:0x906ff0 (378 B)
template unsigned short EntityLagDataTree_t::InsertAllowDuplicates(const EntityLagDataMap_t::Node_t&);
