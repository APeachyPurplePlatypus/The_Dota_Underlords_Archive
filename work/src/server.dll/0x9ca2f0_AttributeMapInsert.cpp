// src: RTTI - CEconItemAttributeDefinition vtable at server.dll 0xf98350.
// CEconItemSchema::m_mapAttributes at +0x198 is searched before this insert
// in the schema loader at 0x9b3c70.
#include "source2/econ_item_attribute.h"
#include "source2/tier1/utlmap.h"

using AttributeMap = CUtlMap<int, CEconItemAttributeDefinition, int, CDefLess<int>>;
static_assert(sizeof(AttributeMap::CTree::Node_t) == 0x78, "attribute tree stride");

// src: guess - the equal-key path allocates a right child without descending.
template <>
int AttributeMap::CTree::InsertAllowDuplicates(const AttributeMap::Node_t& value) {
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

// src: public SDK - CUtlMap::Insert(const KeyType_t&).
template <>
int AttributeMap::Insert(const int& key) {
    return m_Tree.InsertAllowDuplicates(Node_t(key));
}
