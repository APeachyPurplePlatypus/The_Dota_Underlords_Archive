// src: RTTI .?AVCInventoryManager@@ (client.dll vtable 0xe40c20; slot 4, shared with CDACInventoryManager 0xe40e00);
//      public TF2 econ_item_inventory.cpp CInventoryManager::LevelShutdownPostEntity (drops the attribute class strings)
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/dac_inventory.h"
#include "../../include/source2/econ_item_attribute.h"
#include "../../include/source2/econ_item_system.h"

// client.dll:0x8f29a0 (225 B)
void CInventoryManager::GameShutdown(const EventGameShutdown_t& msg) {
    auto& mapAttrDefs = ItemSystem()->GetItemSchema()->m_mapAttributes;
    FOR_EACH_MAP_FAST(mapAttrDefs, i) {
        mapAttrDefs[i].ClearStringCache();
    }

    const int nInventories = m_vecInventories.Count();
    for (int i = 0; i < nInventories; i++) {
        delete m_vecInventories[i];
    }
    m_vecInventories.Purge();
}
