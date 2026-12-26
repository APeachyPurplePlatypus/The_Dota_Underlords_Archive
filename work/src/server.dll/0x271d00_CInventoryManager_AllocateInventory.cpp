// src: RTTI slot 42 of .?AVCInventoryManager@@ and .?AVCDACInventoryManager@@ (server.dll:0x271d00, 325 B);
//      constructor as client.dll:0x8f4640 (public Source SDK 2013 econ_item_inventory.cpp)
#include "../../include/source2/dac_inventory.h"

inline CPlayerInventory::CPlayerInventory() : m_OwnerID(0, 0) {
    m_bSubscribed = false;
    m_bGotItemsFromGC = false;
    m_aInventoryItems.PurgeAndDeleteElements();
    m_pSOCache = nullptr;
    m_bHasLoanerItems = false;
}

// server.dll:0x271d00. The slot of the managers' tables; the object is not used. guess: name
CPlayerInventory* CreatePlayerInventory(CInventoryManager*) {
    return new CPlayerInventory;
}
