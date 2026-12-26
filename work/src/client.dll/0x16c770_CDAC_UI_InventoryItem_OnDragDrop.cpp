// src: RTTI .?AVCDAC_UI_InventoryItem@@ (handler registered by the constructor client.dll:0x169040); str "itemslot"
#include "include/p9_dac_ui_inventoryitem.h"
#include "source2/dac_game_manager.h"

// client.dll:0x16c770. The definition that is looked up is not used (a check that is compiled out).
bool CDAC_UI_InventoryItem::OnDragDrop(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget,
                                       const panorama::CPanelPtr<panorama::IUIPanel>& hDragged) {
    int nDraggedSlot = hDragged.Get()->GetAttribute("itemslot", -1);
    if (nDraggedSlot != m_nSlot && nDraggedSlot != -1)
        g_pDACGameManager->FindItemDefinition(m_nItemDef);
    return true;
}
