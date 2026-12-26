// src: RTTI CDAC_UI_Hud (handler registered by the constructor 0x14e700, event "DACHideMenuButtons"); str "MenuButtonsVisible"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_dac_input.h"

// client.dll:0x15d100 (50 B)
bool CDAC_UI_Hud::OnHideMenuButtons() {
    m_pPanel->RemoveClass("MenuButtonsVisible");
    g_DACInput.SetInputMode(1, false);
    return true;
}
