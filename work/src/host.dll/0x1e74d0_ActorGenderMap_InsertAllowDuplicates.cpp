// src: public SDK tier1/utlrbtree.h Insert;
//      str "CUtlRBTree<struct CUtlMap<char const *,enum gender_t,unsigned char,...>" @ host.dll:0x33dc70;
//      host.dll:0x1e74d0 (378 B), called by CHostUtils::LoadActorGenders (host.dll:0x1e68d0 @ 0x1e6a91).
// Canonical recipe: area=engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/tier1/utlmap.h"

enum gender_t : int; // src: str host.dll:0x33dc70

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& value) {
    I parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        I current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](I p, bool isLeft) -> I {
        I node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

typedef CUtlMap<const char*, gender_t, unsigned char> ActorGenderMap_t;
template unsigned char ActorGenderMap_t::CTree::InsertAllowDuplicates(const ActorGenderMap_t::Node_t& value);
