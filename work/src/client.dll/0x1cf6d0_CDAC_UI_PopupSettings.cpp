// src: RTTI (.?AVCDAC_UI_PopupSettings@@ in client.dll:0x1cf6d0)
// Reconstructed CDAC_UI_PopupSettings::~CDAC_UI_PopupSettings.

#include "../../include/source2/client_ui_popup_settings.h"

CDAC_UI_PopupSettings::~CDAC_UI_PopupSettings() {
    if (g_pPopupSettingsHudPanelA) {
        g_pPopupSettingsHudPanelA->m_pPanel->RemoveClass("SettingsPanelVisible");
    }
    if (g_pDACUIMain) {
        g_pDACUIMain->m_pPanel->RemoveClass("SettingsPanelVisible");
    }
}
