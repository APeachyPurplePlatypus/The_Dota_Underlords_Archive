// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h"
//      server.dll:0x770570 / client.dll:0x724ac0 (363 B) CGameEntitySystem +0x2070 class factory map InsertAllowDuplicates
//      called by server.dll:0x741bf0/0x741caa (inserts class name -> { IEntityFactory*, int priority }, node stride 0x28)
#include <stdint.h>

#include "source2/tier1/utlmap.h"

class IEntityFactory;

// src: guess - CGameEntitySystem +0x2070 map value (factory pointer + registration priority, server.dll:0x741caa)
struct EntityFactoryEntry_t {
    IEntityFactory* m_pFactory;
    int32_t m_nPriority;
};
static_assert(sizeof(EntityFactoryEntry_t) == 16, "EntityFactoryEntry_t size");

using EntityFactoryKeyLess_t = bool (*)(const char* const&, const char* const&);
using EntityFactoryMap_t = CUtlMap<const char*, EntityFactoryEntry_t, int, EntityFactoryKeyLess_t>;
using EntityFactoryTree_t = EntityFactoryMap_t::CTree;

extern template int EntityFactoryTree_t::NewNode(const EntityFactoryMap_t::Node_t* pCopyFrom);
extern template void EntityFactoryTree_t::InsertRebalance(int elem);

template <>
int EntityFactoryTree_t::InsertAllowDuplicates(const EntityFactoryMap_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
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

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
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
