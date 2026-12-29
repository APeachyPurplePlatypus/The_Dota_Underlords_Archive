// src: CEconItemSchema::m_mapAssetModifiers (server.dll:0x9b6d0b, client.dll:0x90f52b);
//      public SDK tier1/utlmap.h (CUtlMap<int, AssetModifier_t, int, CDefLess<int>>::Insert).
//      server.dll:0x9ca140, client.dll:0x920460
#include "source2/econ_schema_map_elements.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlrbtree_insert.h"

using AssetModifierMap = CUtlMap<int, AssetModifier_t, int, CDefLess<int>>;
static_assert(sizeof(AssetModifierMap::CTree::Node_t) == 0x48, "AssetModifierMap node size");

template <>
int AssetModifierMap::Insert(const int& key, const AssetModifier_t& insert) {
    Node_t node(key, insert);
    return m_Tree.InsertAllowDuplicates(node);
}
