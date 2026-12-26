// src: RTTI .?AVCDAC_UI_Popup_Steam_Login@@ (client.dll); str "State", "Username". Handler registered by the constructor
// client.dll:0x1d0490 for event symbols 0x10a9210 and 0x10a924c. Area game.
#include "../../include/source2/client_ui_popup_steam_login.h"

using namespace panorama;

// client.dll:0x1d0920
bool CDAC_UI_Popup_Steam_Login::OnResetState() {
    m_pPanel->SwitchClass("State", g_SymSteamLoginStateDefault.Get());
    IUIPanel* pPanel = m_pPanel->FindChildInLayoutFile("Username");
    if (pPanel) {
        CPanel2D* pUsername = static_cast<CPanel2D*>(pPanel->ClientPtr());
        if (pUsername && pUsername->m_pPanel->IsEnabled())
            pUsername->m_pPanel->SetFocus();
    }
    return true;
}

// client.dll:0x1d0d70
bool CDAC_UI_Popup_Steam_Login::OnSteamGuardNeeded() {
    m_pPanel->SwitchClass("State", g_SymSteamLoginStateSteamGuard.Get());
    IUIPanel* pPanel = m_pPanel->FindChildInLayoutFile("SteamGuard");
    if (pPanel) {
        CPanel2D* pSteamGuard = static_cast<CPanel2D*>(pPanel->ClientPtr());
        if (pSteamGuard && pSteamGuard->m_pPanel->IsEnabled())
            pSteamGuard->m_pPanel->SetFocus();
    }
    return true;
}
