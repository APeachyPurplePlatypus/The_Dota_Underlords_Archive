// src: RTTI CDAC_UI_Hud (handler registered by the constructor 0x14e700); str "MenuButtonsVisible"
#include "../../include/source2/client_panorama_social_hud_handlers.h"
#include "../../include/source2/client_dac_input.h"

// guess: name (toggles the menu-button strip and puts the input system in the matching mode)
bool CDAC_UI_Hud::OnToggleMenuButtons()
{
    m_pPanel->ToggleClass("MenuButtonsVisible");
    g_DACInput.SetInputMode(1, m_pPanel->HasClass("MenuButtonsVisible"));
    return true;
}
