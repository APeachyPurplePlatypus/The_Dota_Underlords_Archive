// src: str - CEconItemSchema::BInsertLootlist at server.dll 0x9b5a10
// calls this for m_mapLootLists, a by-value name map at +0x2b8.
#include "source2/econ_loot_list_definition.h"
#include "source2/tier1/utlmap.h"

using LootListMap = CUtlMap<const char*, CEconLootListDefinition, int>;
static_assert(sizeof(LootListMap::CTree::Node_t) == 0xe0, "loot list tree stride");

// src: guess - insert a fresh node even if the comparator finds an equal key.
template <>
int LootListMap::CTree::InsertAllowDuplicates(const LootListMap::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;
    int current = Root();
    while (current != InvalidIndex()) {
        parent = current;
        if (m_LessFunc(value, Element(current))) {
            left = true;
            current = Links(current).m_Left;
        } else if (m_LessFunc(Element(current), value)) {
            left = false;
            current = Links(current).m_Right;
        } else {
            int node = NewNode(&value);
            LinkToParent(node, current, false);
            InsertRebalance(node);
            ++m_NumElements;
            return node;
        }
    }

    int node = NewNode(&value);
    LinkToParent(node, parent, left);
    InsertRebalance(node);
    ++m_NumElements;
    return node;
}

template <>
int LootListMap::Insert(const KeyType_t& key) {
    return m_Tree.InsertAllowDuplicates(Node_t(key));
}
