// src: RTTI .?AVCInventoryManager@@ (server.dll vtable 0xd95440, slot 4); the client twin is client.dll:0x8f29a0.
//      The server class is smaller than the client one: its inventories start at +0x10.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w30_entity_fog_nav_ops.h"
#include "../../include/source2/econ_item_attribute.h"
#include "../../include/source2/econ_item_system.h"

// server.dll:0x99afc0 (225 B)
void CServerInventoryManagerOps::GameShutdown(const EventGameShutdown_t& msg) {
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
