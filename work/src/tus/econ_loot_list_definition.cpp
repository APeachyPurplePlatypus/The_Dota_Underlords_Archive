// src: RTTI (CEconLootListDefinition::Reset 2-DLL open pair = 270 B, exact-refs:
//            server.dll:0x9a38e0 & client.dll:0x8fbf50).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "source2/econ_loot_list_definition.h"

void CEconLootListDefinition::Reset() {
    m_vecItems.Purge();
    m_vecItemWeights.Purge();
    m_nTotalWeight = 0;
}
