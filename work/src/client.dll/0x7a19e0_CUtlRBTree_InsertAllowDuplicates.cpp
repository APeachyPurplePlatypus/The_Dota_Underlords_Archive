// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//      `CUtlRBTree<struct CUtlMap<enum WeaponSound_t,class CUtlString,unsigned short,...>` at client.dll:0xe5edf0),
//      RTTI (`GameFileWeaponInfo_t`);
//      client.dll:0x7a19e0 (378 B) — called from client.dll:0x7a0940 (GameFileWeaponInfo_t::Parse) to insert shoot sounds
//      into CUtlMap<WeaponSound_t, CUtlString, unsigned short>; calls NewNode (client.dll:0x7a1de0) and
//      InsertRebalance (client.dll:0x1b8040).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

enum WeaponSound_t : int;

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

using WeaponSoundMap_t = CUtlMap<WeaponSound_t, CUtlString, unsigned short>;

// client.dll:0x7a19e0 (378 B)
template unsigned short WeaponSoundMap_t::CTree::InsertAllowDuplicates(const WeaponSoundMap_t::Node_t&);
