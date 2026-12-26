// src: str (`public/tier1/utlrbtree.h`), matched callee client.dll:0x8b86f0 (CUtlRBTree<AsyncCaption_t::BlockInfo_t>::NewNode)
//      and client.dll:0x1b8040 (InsertRebalance); client.dll:0x8b7760 (378 B).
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

// src: public Source SDK game/client/hud_closecaption.cpp (AsyncCaption_t::BlockInfo_t)
struct AsyncCaption_t {
    struct BlockInfo_t {
        int fileindex;
        int blocknum;
        uint16_t firstelement;
        uint16_t numelements;
        uint16_t lastelement;
        uint16_t reserved;
    };
};
static_assert(sizeof(AsyncCaption_t::BlockInfo_t) == 0x10, "AsyncCaption_t::BlockInfo_t size");

using AsyncCaptionBlockLess_t = bool (*)(const AsyncCaption_t::BlockInfo_t&, const AsyncCaption_t::BlockInfo_t&);
using AsyncCaptionBlockTree_t = CUtlRBTree<
    AsyncCaption_t::BlockInfo_t,
    unsigned short,
    AsyncCaptionBlockLess_t,
    CUtlMemory<UtlRBTreeNode_t<AsyncCaption_t::BlockInfo_t, unsigned short>, unsigned short> >;

template unsigned short AsyncCaptionBlockTree_t::InsertAllowDuplicates(const AsyncCaption_t::BlockInfo_t&);
