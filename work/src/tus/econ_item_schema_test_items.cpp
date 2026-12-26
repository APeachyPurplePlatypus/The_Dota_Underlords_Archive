// src: CEconItemSchema vtables client.dll:0xe42940 / server.dll:0xda8b80, slots 42, 45 and 47; str "ItemTest_CreateTestItemSet:  %s\n"
//      and "test item set %s already exists" (client.dll:0xeb4008, 0xeb3f70). Method names: guess, after these texts.
#include "source2/econ_item_schema.h"
#include "source2/tier1/utlstring.h"

// server.dll:0x9ba180 / client.dll:0x912930 (57 B)
bool CEconItemSchema::IsLoanerItemDefinition(uint32_t unDefIndex) const {
    return m_mapTestItems.FindKey(item_definition_index_t(unDefIndex)) != m_mapTestItems.InvalidIndex();
}

// server.dll:0x9ba9d0 / client.dll:0x913180 (581 B)
void CEconItemSchema::GetTestItemSetNames(CUtlVector<CUtlString>& vecNames) const {
    FOR_EACH_MAP(m_mapTestItemSets.m_Elements, i) {
        vecNames.AddToTail(m_mapTestItemSets.m_Elements.Key(i));
    }
}

// server.dll:0x9bafc0 / client.dll:0x913770 (517 B)
void CEconItemSchema::GetTestItemDefinitionIndices(CUtlVector<item_definition_index_t>& vecIndices) const {
    vecIndices.RemoveAll();
    FOR_EACH_MAP(m_mapTestItems, i) {
        vecIndices.AddToTail(m_mapTestItems.Key(i));
    }
}
