// src: str - NewNode at server.dll:0x869170 names CUtlMap<CEntityIndex, float,
// unsigned short, bool (*)(const CEntityIndex&, const CEntityIndex&)> at 0x8692d9.
// The caller at 0x856e88 inserts an entity index and a timestamp on lookup failure.
#include "source2/entityindex.h"
#include "source2/tier1/utlmap.h"

using EntityTimeMap = CUtlMap<CEntityIndex, float>;
static_assert(sizeof(EntityTimeMap::CTree::Node_t) == 16, "entity time tree node");

// src: guess - equal keys take the right link of the matching node.
template <>
unsigned short EntityTimeMap::CTree::InsertAllowDuplicates(const EntityTimeMap::Node_t& entry) {
    unsigned short parent = InvalidIndex();
    bool left = false;
    auto findExisting = [&]() {
        auto current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(entry, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), entry)) {
                left = false;
                current = RightChild(current);
            } else {
                return true;
            }
        }
        return false;
    };
    if (findExisting()) {
        const auto index = NewNode(&entry);
        LinkToParent(index, parent, false);
        InsertRebalance(index);
        ++m_NumElements;
        return index;
    }

    const auto index = NewNode(&entry);
    LinkToParent(index, parent, left);
    InsertRebalance(index);
    ++m_NumElements;
    return index;
}
