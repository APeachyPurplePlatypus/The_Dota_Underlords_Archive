// CUtlVector<LootListAdditionalDrop_t>::InsertMultipleBefore.
// src: RTTI .?AVCEconLootListDefinition@@ (server.dll:0x9d55e8 CUtlRBTree<CUtlMap<const char*, CEconLootListDefinition, int>>);
//      called by CEconLootListDefinition::m_vecAdditionalDrops copy helper server.dll:0x9cb029 -> 0x9d48b0, client.dll:0x92c360.
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/econ_loot_list_definition.h"

// src: server.dll:0x9d48b0 (340 B, 6 chunks), client.dll:0x92c360 (340 B, 6 chunks)
template int CUtlVector<LootListAdditionalDrop_t>::InsertMultipleBefore(int, int);
