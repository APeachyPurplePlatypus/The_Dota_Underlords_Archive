// src: str (`public/tier1/utlrbtree.h`), work/include/source2/tier1/utlrbtree.h;
//      client.dll:0x813920 (362 B, NewNode 0x816510) — CUtlRBTree::InsertAllowDuplicates
//      for 32-byte entries with uint32_t indices (48-byte tree nodes); calls InsertRebalance at client.dll:0x12cc30.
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

// src: guess - 32-byte RBTree entry with unsigned int node indices (48-byte UtlRBTreeNode_t, sibling of 0x813440)
struct ClientRBTreeEntry32Secondary_t {
    uint64_t m_nKey;
    uint64_t m_nValueA;
    uint64_t m_nValueB;
    uint64_t m_nValueC;
};
static_assert(sizeof(ClientRBTreeEntry32Secondary_t) == 32, "ClientRBTreeEntry32Secondary_t size");

using ClientRBTreeU32_32Secondary_t = CUtlRBTree<ClientRBTreeEntry32Secondary_t, unsigned int>;
template unsigned int ClientRBTreeU32_32Secondary_t::InsertAllowDuplicates(const ClientRBTreeEntry32Secondary_t&);
