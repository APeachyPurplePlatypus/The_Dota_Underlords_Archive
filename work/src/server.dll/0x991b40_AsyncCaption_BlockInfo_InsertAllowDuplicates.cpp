// src: str (`resource/subtitles/closecaption_english.dat`, `AsyncCaption_t::LoadFromFile_Internal`), header (`work/include/source2/hud_closecaption.h`);
//      server.dll:0x991b40 (378 B) — called from AsyncCaption_t::operator= (server.dll:0x98e490 / 0x98e57d) to copy
//      AsyncCaption_t::m_RequestedBlocks; calls CUtlRBTree::NewNode (server.dll:0x992220) and InsertRebalance (server.dll:0x09b560).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/hud_closecaption.h"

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

using RequestedBlockTree_t = CUtlRBTree<
    AsyncCaption_t::BlockInfo_t,
    unsigned short,
    bool (*)(const AsyncCaption_t::BlockInfo_t&, const AsyncCaption_t::BlockInfo_t&),
    CUtlMemory<UtlRBTreeNode_t<AsyncCaption_t::BlockInfo_t, unsigned short>, unsigned short> >;

// server.dll:0x991b40 (378 B)
template unsigned short RequestedBlockTree_t::InsertAllowDuplicates(const AsyncCaption_t::BlockInfo_t&);
