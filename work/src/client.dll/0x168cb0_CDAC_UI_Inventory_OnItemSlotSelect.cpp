// src: RTTI .?AVCDAC_UI_Inventory@@ (handler registered by the constructor client.dll:0x167b90);
//      str "ControllerHighlightingItem"
#include "source2/client_dac_input.h"
#include "source2/client_panorama_inventory_debug_event_parsers.h"
#include "source2/client_ui_inventory.h"

// client.dll:0x168c00
bool CDAC_UI_Inventory::OnItemSlotDigitalNavigateCancel() {
    if (m_nHighlightedSlot >= m_vecItems.Count()) {
        m_nHighlightedSlot = -1;
        return true;
    }
    if (m_nHighlightedSlot >= 0) {
        panorama::CPanel2D* pItem = m_vecItems[m_nHighlightedSlot];
        pItem->m_pPanel->SetHasClass("ControllerHighlightingItem", false);
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACInventoryMouseOut(pItem));
        m_nHighlightedSlot = -1;
        g_DACInput.SetInputMode(6, false);
    }
    return true;
}

// client.dll:0x168cb0
bool CDAC_UI_Inventory::OnItemSlotDigitalNavigateSelect() {
    if (m_nHighlightedSlot >= m_vecItems.Count()) {
        m_nHighlightedSlot = -1;
        return true;
    }
    if (m_nHighlightedSlot >= 0) {
        panorama::CPanel2D* pItem = m_vecItems[m_nHighlightedSlot];
        pItem->m_pPanel->SetHasClass("ControllerHighlightingItem", false);
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACInventoryItemPlacementDigitalNavigateStart(pItem));
        m_nHighlightedSlot = -1;
    }
    return true;
}
