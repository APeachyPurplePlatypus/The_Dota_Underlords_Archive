// Trees of the maps of CEconItemSchema: Purge and destructors
// src: see source2/econ_schema_map_elements.h and source2/econ_item_schema.h; ~CEconItemSchema (server.dll:0x2981c0) passes the members
//      named below. The linker folded trees of other elements of the same size into some of them.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_schema.h"
#include "source2/econ_schema_map_elements.h"

// +0x108: Purge server.dll:0x297870, client.dll:0x6b0e60 (315 B)
typedef CUtlMap<int, autograph_t, int, CDefLess<int> > AutographMap_t;
template void CUtlRBTree<AutographMap_t::Node_t, int, AutographMap_t::CKeyLess>::Purge();

// +0x1c8: Purge server.dll:0x297a70, client.dll:0x6b1060 (330 B)
typedef CUtlMap<int, AssetModifier_t, int, CDefLess<int> > AssetModifierMap_t;
template void CUtlRBTree<AssetModifierMap_t::Node_t, int, AssetModifierMap_t::CKeyLess>::Purge();

// +0x1f8, +0x228 and, folded, +0x458: Purge server.dll:0x297bc0, client.dll:0x6b11b0 (187 B)
typedef CUtlMap<uint32_t, ItemPartner_t, int, CDefLess<uint32_t> > ItemPartnerMap_t;
template void CUtlRBTree<ItemPartnerMap_t::Node_t, int, ItemPartnerMap_t::CKeyLess>::Purge();

// +0x4e8: Purge server.dll:0x2980f0, client.dll:0x6ad7a0 (193 B)
typedef CUtlMap<item_definition_index_t, item_definition_index_t, int, CDefLess<item_definition_index_t> > ItemRemapMap_t;
template void CUtlRBTree<ItemRemapMap_t::Node_t, int, ItemRemapMap_t::CKeyLess>::Purge();

// +0xa8: destructor server.dll:0x2976b0, client.dll:0x6ada80 (218 B)
typedef CUtlMap<int, CEconItemRarityDefinition, int, CDefLess<int> > RarityMap_t;
template CUtlRBTree<RarityMap_t::Node_t, int, RarityMap_t::CKeyLess>::~CUtlRBTree();

// +0xd8 and, folded, +0x360: destructor server.dll:0x297790, client.dll:0x6adb60 (218 B)
typedef CUtlMap<int, CEconItemQualityDefinition, int, CDefLess<int> > QualityMap_t;
template CUtlRBTree<QualityMap_t::Node_t, int, QualityMap_t::CKeyLess>::~CUtlRBTree();

// +0x4b8: destructor server.dll:0x298010, client.dll:0x6adc40 (221 B)
typedef CUtlMap<uint32_t, kill_eater_score_type_t, int, CDefLess<uint32_t> > KillEaterScoreTypeMap_t;
template CUtlRBTree<KillEaterScoreTypeMap_t::Node_t, int, KillEaterScoreTypeMap_t::CKeyLess>::~CUtlRBTree();
