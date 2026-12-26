#pragma once
// src: RTTI (.?AVCDAC_UI_PopupSettings@@ in client.dll:0x1cf6d0;
//      str "SettingsPanelVisible" @ 0xd42638)
// Canonical Source 2 CDAC_UI_PopupSettings header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "client_ui_main.h" // g_pDACUIMain
#include "client_ui_popup.h"
#include "panorama_panel2d.h"

extern panorama::CPanel2D* g_pPopupSettingsHudPanelA; // src: client.dll:0x1131c08

class CDAC_UI_PopupSettings : public CUI_Popup {
public:
    // src: expanded in client.dll:0x113070
    CDAC_UI_PopupSettings(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_settings.xml", false, false);
        if (g_pPopupSettingsHudPanelA)
            g_pPopupSettingsHudPanelA->m_pPanel->AddClass("SettingsPanelVisible");
        if (g_pDACUIMain)
            g_pDACUIMain->m_pPanel->AddClass("SettingsPanelVisible");
    }
    void OnPopupClosed(); // src: client.dll:0x1cf760 (slot 80) guess: name, as in client_ui_popup_reward.h
    virtual ~CDAC_UI_PopupSettings() override; // src: client.dll:0x1cf6d0
};
static_assert(sizeof(CDAC_UI_PopupSettings) == 0x58, "CDAC_UI_PopupSettings size");
