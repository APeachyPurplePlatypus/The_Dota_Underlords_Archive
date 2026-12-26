// src: vtable of CEconItemSchema (slots 28..30); names: public TF2 econ_item_schema.h, slot 30 guess
#include "source2/econ_item_schema.h"
#include "source2/econ_loot_list_definition.h"

// server.dll:0x297170 / client.dll:0x666d30 (166 B)
int CEconItemSchema::GetLootListIndex(const char* pListName) const {
    int iIdx = m_mapLootLists.Find(pListName);
    return iIdx;
}

// server.dll:0x297040 / client.dll:0x666c00 (235 B)
const CEconLootListDefinition* CEconItemSchema::GetLootListByName(const char* pListName, int* out_piIndex) const {
    int iIdx = m_mapLootLists.Find(pListName);
    if (out_piIndex) {
        *out_piIndex = iIdx;
    }
    return m_mapLootLists.IsValidIndex(iIdx) ? &m_mapLootLists.m_Elements[iIdx] : nullptr;
}
