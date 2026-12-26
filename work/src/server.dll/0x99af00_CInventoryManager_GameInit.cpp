// src: RTTI .?AVCInventoryManager@@ (server.dll vtable 0xd95440, slot 3); the client form is client.dll:0x8f28e0.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w30_entity_fog_nav_ops.h"
#include "../../include/source2/econ_item_attribute.h"
#include "../../include/source2/econ_item_def.h"
#include "../../include/source2/econ_item_system.h"

// server.dll:0x99af00 (182 B)
void CServerInventoryManagerOps::GameInit(const EventGameInit_t& msg) {
    auto& mapItemDefs = ItemSystem()->GetItemSchema()->m_mapItems;
    FOR_EACH_MAP_FAST(mapItemDefs, i) {
        mapItemDefs[i]->SetHasBeenLoaded(true);
    }

    auto& mapAttrDefs = ItemSystem()->GetItemSchema()->m_mapAttributes;
    FOR_EACH_MAP_FAST(mapAttrDefs, i) {
        mapAttrDefs[i].ClearStringCache();
    }

    ItemSystem()->ReloadWhitelist();
}
