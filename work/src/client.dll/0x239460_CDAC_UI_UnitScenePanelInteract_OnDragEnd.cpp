// src: event "DragEnd" registered by the constructor (client.dll:0x2390ee); str "Dragging"
#include "source2/client_dac_ui_unit_scene_panel.h"

// client.dll:0x239460
bool CDAC_UI_UnitScenePanelInteract::OnDragEnd(const panorama::CPanelPtr<panorama::IUIPanel>&) {
    m_pPanel->RemoveClass("Dragging");
    m_hDragPanel.Get()->DeleteAsync(0.0f);
    m_hDragPanel.m_Handle = g_InvalidPanelHandle;
    m_nLastDragX = k_nNoDragPosition;
    m_pDraggedUnit = nullptr;
    return true;
}
