// src: str (`public/tier1/utlrbtree.h`), work/include/source2/tier1/utlrbtree.h;
//      client.dll:0x938c40 (347 B, NewNode 0x938ff0, InsertRebalance 0x939570) —
//      CUtlRBTree::InsertAllowDuplicates for 12-byte entries with signed int indices (28-byte tree nodes)
//      and inline stateless comparator ordering by signed int at +4 then unsigned int at +0.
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

// src: guess - 12-byte priority-keyed RBTree entry (28-byte UtlRBTreeNode_t with int links)
struct ClientRBTreePriorityEntry_t {
    uint32_t m_nSubKey;
    int32_t m_nPriority;
    uint32_t m_nPayload;
};
static_assert(sizeof(ClientRBTreePriorityEntry_t) == 12, "ClientRBTreePriorityEntry_t size");

// src: guess - inline stateless comparator for ClientRBTreePriorityEntry_t
struct ClientRBTreePriorityLess_t {
    bool operator()(const ClientRBTreePriorityEntry_t& lhs, const ClientRBTreePriorityEntry_t& rhs) const {
        if (lhs.m_nPriority == rhs.m_nPriority) {
            return lhs.m_nSubKey < rhs.m_nSubKey;
        }
        return lhs.m_nPriority < rhs.m_nPriority;
    }
};

using ClientRBTreePriority_t = CUtlRBTree<ClientRBTreePriorityEntry_t, int, ClientRBTreePriorityLess_t>;
template int ClientRBTreePriority_t::InsertAllowDuplicates(const ClientRBTreePriorityEntry_t&);
