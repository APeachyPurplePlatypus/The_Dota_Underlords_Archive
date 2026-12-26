// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h", public SDK tier1/utlmap.h + econ_item_schema.h:
//      server.dll:0x9ca470 / client.dll:0x920790 (331 B) CUtlMap<int, CEconItemQualityDefinition, int, CDefLess<int>>::Insert(const int&)
//      (NewNode server.dll:0x9d2370 / client.dll:0x929b90, InsertRebalance server.dll:0x204b20 / client.dll:0x1fe8c0)
#include <stdint.h>

#include "source2/econ_item_schema.h"

using QualityMap_t = CUtlMap<int, CEconItemQualityDefinition, int, CDefLess<int>>;
using QualityTree_t = QualityMap_t::CTree;

extern template int QualityTree_t::NewNode(const QualityMap_t::Node_t* pCopyFrom);
extern template void QualityTree_t::InsertRebalance(int elem);

template <class T, class I, typename L, class M>
inline I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& value) {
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

template <typename K, typename T, typename I, typename LessFunc_t>
I CUtlMap<K, T, I, LessFunc_t>::Insert(const KeyType_t& key) {
    Node_t node(key);
    return m_Tree.InsertAllowDuplicates(node);
}

template int QualityMap_t::Insert(const int& key);
