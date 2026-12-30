#include "source2/client_gc_backpack_sort_finished.h"
#include "source2/client_inventory_manager.h"

extern const uint32_t g_nBackpackSortParam; // src: client.dll:0xeade10

bool CGBackpackSortFinished::BRunFromPacket(IMsgNetPacket*) {
    constexpr int kBackpackSortFinished = 4;
    CInventoryManager* inventoryManager = &g_InventoryManager;
    inventoryManager->m_bSortInProgress = false;
    CPlayerInventory* inventory = inventoryManager->GetLocalInventory();
    inventory->SendInventoryUpdatedEvent(kBackpackSortFinished, g_nBackpackSortParam, 0);
    return true;
}
