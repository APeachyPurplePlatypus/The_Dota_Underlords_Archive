// src: RTTI .?AVCDAC_UI_Settings_Panel@@ (client.dll). Handlers registered by the constructor client.dll:0x2059b0.
// Area game.
#include "../../include/source2/client_ui_settings_panel.h"

using namespace panorama;

// client.dll:0x20cd20; event "DACUpdateKeyBindingsText" (symbol 0x10b2310): refresh the label of every key-binder row.
bool CDAC_UI_Settings_Panel::OnUpdateKeyBindingsText() {
    for (int i = 0; i < g_SettingsKeyBinderIDs.Count(); i++) {
        const char* pchID = g_SettingsKeyBinderIDs[i];
        IUIPanel* pPanel = m_pPanel->FindChildInLayoutFileRequired(pchID);
        CDAC_UI_SettingsKeyBinder* pBinder = pPanel ? static_cast<CDAC_UI_SettingsKeyBinder*>(pPanel->ClientPtr()) : nullptr;
        pBinder->UpdateKeyBindingText();
    }
    return true;
}
