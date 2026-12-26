// src: RTTI .?AVCInventoryManager@@ (client.dll vtable 0xe40c20; slot 3, shared with CDACInventoryManager 0xe40e00)
//   GameInit (0x8f28e0, 190 B); public TF2 econ_item_inventory.cpp CInventoryManager::LevelInitPreEntity
//   (marks every item definition as loaded, then resets the cached attribute class strings).
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_inventory.h"
#include "../../include/source2/econ_item_attribute.h"
#include "../../include/source2/econ_item_def.h"
#include "../../include/source2/econ_item_system.h"

// client.dll:0x8f28e0 (190 B)
void CInventoryManager::GameInit(const EventGameInit_t& msg) {
    auto& mapItemDefs = ItemSystem()->GetItemSchema()->m_mapItems;
    FOR_EACH_MAP_FAST(mapItemDefs, i) {
        mapItemDefs[i]->SetHasBeenLoaded(true);
    }

    auto& mapAttrDefs = ItemSystem()->GetItemSchema()->m_mapAttributes;
    FOR_EACH_MAP_FAST(mapAttrDefs, i) {
        mapAttrDefs[i].ClearStringCache();
    }

    OnPostSchemaReloaded();
}
