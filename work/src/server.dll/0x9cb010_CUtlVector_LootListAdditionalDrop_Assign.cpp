// src: RTTI .?AVCEconLootListDefinition@@ (m_vecAdditionalDrops at +0x08);
//      called by CEconLootListDefinition copy helper server.dll:0x9a0080 -> 0x9cb010 (699 B, 3 chunks),
//      client.dll:0x8f8710 -> 0x921f00 (699 B, 3 chunks).
// Canonical recipe: game area (14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/econ_loot_list_definition.h"

// src: server.dll:0x9cb010 (699 B, 3 chunks), client.dll:0x921f00 (699 B, 3 chunks)
template CUtlVector<LootListAdditionalDrop_t>&
CUtlVector<LootListAdditionalDrop_t>::operator=(const CUtlVector<LootListAdditionalDrop_t>&);
