// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" and matched NewNode symbols:
//      server.dll:0x868660 (365 B) CUtlMap<CEntityIndex, float, unsigned short>::CTree::InsertAllowDuplicates (NewNode 0x869170)
//      server.dll:0x868cb0 (362 B) CUtlMap<const char*, BasicGameStatsRecord_t, unsigned short>::CTree::InsertAllowDuplicates (NewNode 0x8693d0)
#include <stdint.h>

#include "source2/entityindex.h"
#include "source2/server_gamestats.h"
#include "source2/tier1/utlmap.h"

using EntityIndexLess_t = bool (*)(const CEntityIndex&, const CEntityIndex&);
using StrKeyLess_t = bool (*)(const char* const&, const char* const&);

using EntityIndexFloatMap_t = CUtlMap<CEntityIndex, float, unsigned short, EntityIndexLess_t>;
using EntityIndexFloatTree_t = EntityIndexFloatMap_t::CTree;

using BasicGameStatsMap_t = CUtlMap<const char*, BasicGameStatsRecord_t, unsigned short, StrKeyLess_t>;
using BasicGameStatsTree_t = BasicGameStatsMap_t::CTree;

extern template unsigned short EntityIndexFloatTree_t::NewNode(const EntityIndexFloatMap_t::Node_t* pCopyFrom);
extern template void EntityIndexFloatTree_t::InsertRebalance(unsigned short elem);

extern template unsigned short BasicGameStatsTree_t::NewNode(const BasicGameStatsMap_t::Node_t* pCopyFrom);
extern template void BasicGameStatsTree_t::InsertRebalance(unsigned short elem);

template <>
unsigned short EntityIndexFloatTree_t::InsertAllowDuplicates(const EntityIndexFloatMap_t::Node_t& value) {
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
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](unsigned short p, bool isLeft) -> unsigned short {
        unsigned short node = NewNode(&value);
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

template <>
unsigned short BasicGameStatsTree_t::InsertAllowDuplicates(const BasicGameStatsMap_t::Node_t& value) {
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
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](unsigned short p, bool isLeft) -> unsigned short {
        unsigned short node = NewNode(&value);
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
