// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h"; assert text of the NewNode that both call
//      (server.dll:0xeed690, client.dll:0xe4db50): CUtlMap<char const *,struct CGameEntitySystem::SpawnGroupEntityFilterInfo_t,int,...>
//      server.dll:0x770570 / client.dll:0x724ac0 (363 B) InsertAllowDuplicates of the map at CGameEntitySystem +0x2070
//      called by server.dll:0x741bf0/0x741caa (inserts name -> { pointer, int }, node stride 0x28)
#include <stdint.h>

#include "source2/tier1/utlmap.h"

class ISpawnGroupEntityFilter; // spawn_group_entity_filter.h

// Only the nested struct; the class itself is in gameentitysystem.h, which does not have the struct.
class CGameEntitySystem {
public:
    struct SpawnGroupEntityFilterInfo_t {
        ISpawnGroupEntityFilter* m_pFilter; // guess: name and type, after the name of the struct
        int32_t m_nPriority;                // guess: name (server.dll:0x741caa)
    };
};
static_assert(sizeof(CGameEntitySystem::SpawnGroupEntityFilterInfo_t) == 16, "SpawnGroupEntityFilterInfo_t size");

using EntityFilterKeyLess_t = bool (*)(const char* const&, const char* const&);
using EntityFilterMap_t = CUtlMap<const char*, CGameEntitySystem::SpawnGroupEntityFilterInfo_t, int, EntityFilterKeyLess_t>;
using EntityFilterTree_t = EntityFilterMap_t::CTree;

template <>
int EntityFilterTree_t::InsertAllowDuplicates(const EntityFilterMap_t::Node_t& value) {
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
