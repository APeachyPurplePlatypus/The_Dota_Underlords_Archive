// src: RTTI .?AVCDACItemSchema@@, .?AVCDACItemDefinition@@
// src: guess - collect definition indices for a global loadout slot (client.dll:0x6a8370)
#define CLIENT_DLL
#include "source2/dac_item_schema.h"
#include "source2/econ_item_view_styles.h"

CUtlVector<item_definition_index_t> CDACItemSchema::GetItemDefsForGlobalLoadoutSlot(int32_t globalLoadoutSlot) const {
    const auto& items = m_mapItems;
    CUtlVector<item_definition_index_t> itemDefs;
    FOR_EACH_MAP_FAST(items, index) {
        const auto* item = static_cast<const CDACItemDefinition*>(items[index]);
        if (item->m_nGlobalLoadoutSlot == globalLoadoutSlot) {
            itemDefs.AddToTail(item_definition_index_t(item->m_nDefIndex));
        }
    }
    return itemDefs;
}
