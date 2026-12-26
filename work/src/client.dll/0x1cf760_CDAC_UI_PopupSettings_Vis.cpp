// client.dll:0x1cf760: CDAC_UI_PopupSettings, vtable slot 80 (RTTI .?AVCDAC_UI_PopupSettings@@), str "SettingsPanelVisible"
#include "source2/client_ui_popup_settings.h"

void CDAC_UI_PopupSettings::OnPopupClosed() {
    if (g_pPopupSettingsHudPanelA)
        g_pPopupSettingsHudPanelA->m_pPanel->RemoveClass("SettingsPanelVisible");
    if (g_pDACUIMain)
        g_pDACUIMain->m_pPanel->RemoveClass("SettingsPanelVisible");
}
