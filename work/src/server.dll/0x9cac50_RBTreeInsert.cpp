// src: str - NewNode at server.dll 0x9d1e50 and client.dll 0x928f30 names this map specialization.
// The caller at server.dll 0x9997d0 inserts a key and a pointer to a vector of modifiers.
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

class CAssetModifier;
struct CAssetModifierContainer {
    class CAssetModifierIndex {
    public:
        unsigned index = 0;
        bool operator<(const CAssetModifierIndex& other) const {
            return index < other.index;
        }
    };
};

using ModifierIndex = CAssetModifierContainer::CAssetModifierIndex;
using ModifierMap = CUtlMap<ModifierIndex, CUtlVector<const CAssetModifier*>*, unsigned short, CDefLess<ModifierIndex>>;
static_assert(sizeof(ModifierMap::CTree::Node_t) == 24, "modifier tree node");

// src: guess - insert with the equal-key branch preserved in this specialization.
template <>
unsigned short ModifierMap::CTree::InsertAllowDuplicates(const ModifierMap::Node_t& value) {
    unsigned short parent = InvalidIndex();
    bool left = false;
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
            unsigned short node = NewNode(&value);
            LinkToParent(node, current, false);
            InsertRebalance(node);
            ++m_NumElements;
            return node;
        }
    }

    unsigned short node = NewNode(&value);
    LinkToParent(node, parent, left);
    InsertRebalance(node);
    ++m_NumElements;
    return node;
}
