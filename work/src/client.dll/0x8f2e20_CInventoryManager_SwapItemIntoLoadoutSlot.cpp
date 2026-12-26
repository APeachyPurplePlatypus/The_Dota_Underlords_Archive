#define SOURCE2_NO_GLOBAL_NEW
#include "source2/dac_inventory.h"

// src: guess - client.dll:0x8f2e20, slot 49 of CInventoryManager and CDACInventoryManager.
void CInventoryManager::SwapItemIntoLoadoutSlot(CEconItemView* pItem, int32_t nSlot) {
    CEconItemView* pDisplaced = FindItemInLoadoutSlot(nSlot);
    if (pDisplaced) {
        SetItemLoadoutSlot(pDisplaced, GetLoadoutSlotForPosition(pItem->m_iInventoryPosition),
                           false, false);
    }
    SetItemLoadoutSlot(pItem, nSlot, false, false);
}
