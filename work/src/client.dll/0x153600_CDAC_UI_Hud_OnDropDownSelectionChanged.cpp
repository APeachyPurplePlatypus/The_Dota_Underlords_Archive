// src: registered by the CDAC_UI_Hud constructor client.dll:0x14e700
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_main.h"

// client.dll:0x153600 (131 B)
bool CDAC_UI_Hud::OnDropDownSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel) {
    if (m_pHudModeDropDown && hPanel.Get() == m_pHudModeDropDown->UIPanel())
        ApplyHudModeSelection(m_pHudModeDropDown);
    return true;
}
