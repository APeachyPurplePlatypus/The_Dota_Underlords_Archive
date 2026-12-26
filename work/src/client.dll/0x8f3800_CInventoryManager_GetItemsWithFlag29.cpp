// src: RTTI .?AVCInventoryManager@@ slot 48, shared by both inventory manager vtables (client.dll)
//   0x8f3800 (337 B)
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_inventory.h"

// Same form as the public SDK's IsUnacknowledged. guess: name
inline bool HasFlag29(uint32_t iBackendPosition) {
    return (iBackendPosition & kBackendPosition_Flag29) != 0;
}

// client.dll:0x8f3800 (337 B) guess: name
bool CInventoryManager::GetItemsWithFlag29(CUtlVector<CEconItemView*>* pItems) {
    CPlayerInventory* pInventory = GetLocalInventory();
    if (!pInventory)
        return false;

    for (int i = 0; i < pInventory->m_aInventoryItems.Count(); i++) {
        CEconItemView* pItem = pInventory->m_aInventoryItems[i];
        if (HasFlag29(pItem->m_iInventoryPosition)) {
            pItems->AddToTail(pItem);
        }
    }
    return true;
}
