// src: str - NewNode at server.dll:0x1ff4e0 (0x1ff646) names this tree specialization:
//      CUtlRBTree<struct CUtlMap<class item_definition_index_t,unsigned int,unsigned short,
//      bool (__cdecl*)(class item_definition_index_t const &,class item_definition_index_t const &)>::Node_t,
//      unsigned short,class CUtlMap<...>::CKeyLess,class CUtlMemory<...>>
#include <stdint.h>
#include "source2/tier1/utlmap.h"

class item_definition_index_t {
public:
    uint32_t m_Value;
};

using ItemDefCountMap_t = CUtlMap<
    item_definition_index_t,
    unsigned int,
    unsigned short,
    bool (*)(const item_definition_index_t&, const item_definition_index_t&)>;
static_assert(sizeof(ItemDefCountMap_t::CTree::Node_t) == 16, "ItemDefCountMap node size");

template <>
unsigned short ItemDefCountMap_t::CTree::InsertAllowDuplicates(const ItemDefCountMap_t::Node_t& value) {
    unsigned short parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        unsigned short current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return true;
            }
        }
        return false;
    };

    if (findPosition()) {
        unsigned short node = NewNode(&value);
        LinkToParent(node, parent, false);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    }

    unsigned short node = NewNode(&value);
    LinkToParent(node, parent, left);
    InsertRebalance(node);
    ++m_NumElements;
    return node;
}
