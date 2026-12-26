// src: RTTI .?AVCPlayerInventory@@, slot 14; public Source SDK 2013 econ_item_inventory.cpp (method and member names)
#include "source2/dac_inventory.h"

// server.dll:0x99bf80 (131 B)
void CPlayerInventory::RemoveItem(itemid_t iItemID) {
    int iIndex;
    CEconItemView* pEconItem = GetInventoryItemByItemID(iItemID, &iIndex);
    if (pEconItem) {
        ItemIsBeingRemoved(pEconItem);
        m_aInventoryItems.Remove(iIndex);
        delete pEconItem;
    }
}
