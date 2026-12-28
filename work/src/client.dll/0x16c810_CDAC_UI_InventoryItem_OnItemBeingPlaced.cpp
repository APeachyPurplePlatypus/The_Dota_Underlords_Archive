// src: RTTI .?AVCDAC_UI_InventoryItem@@ (handler of the event "DACItemBeingPlaced", registered by its constructor client.dll:0x169040)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_inventoryitem.h"

// client.dll:0x16c810 (146 B)
bool CDAC_UI_InventoryItem::OnItemBeingPlaced(int nSlot) {
    if (m_hDragPanel.Get() && nSlot != m_nSlot)
        OnInventoryItemPlacementDigitalNavigateCancel();
    return true;
}
