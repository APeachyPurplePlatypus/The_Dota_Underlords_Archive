// src: public SDK tier1/utlrbtree.h Insert; the tree type names are the shipped __FUNCTION__ strings of the NewNode
//      instantiations that these functions call.
#include "source2/flex_local_to_global.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlrbtree_insert.h"
#include "source2/tier1/utlvector.h"

class CAssetModifier;
struct CAssetModifierContainer {
    class CAssetModifierIndex {
    public:
        bool operator<(const CAssetModifierIndex& other) const { return m_nValue < other.m_nValue; }

        uint32_t m_nValue; // guess: name; unsigned compare at server.dll:0x9cac9a
    };
};

typedef CUtlMap<CAssetModifierContainer::CAssetModifierIndex, CUtlVector<const CAssetModifier*>*, unsigned short,
                CDefLess<CAssetModifierContainer::CAssetModifierIndex>> AssetModifierMap_t;

extern template unsigned short AssetModifierMap_t::CTree::NewNode(const AssetModifierMap_t::Node_t*); // server.dll:0x9d1e50
extern template void AssetModifierMap_t::CTree::InsertRebalance(unsigned short);                      // server.dll:0x09b560

// server.dll:0x9cac50, client.dll:0x921b40 (334 B)
template unsigned short AssetModifierMap_t::CTree::InsertAllowDuplicates(const AssetModifierMap_t::Node_t&);

extern template unsigned short FlexMap::CTree::NewNode(const FlexMap::Node_t*); // server.dll:0x3c3fa0
extern template void FlexMap::CTree::InsertRebalance(unsigned short);           // server.dll:0x3c4ff0

// server.dll:0x3c3030, client.dll:0x281620 (334 B)
template unsigned short FlexMap::CTree::InsertAllowDuplicates(const FlexMap::Node_t&);
