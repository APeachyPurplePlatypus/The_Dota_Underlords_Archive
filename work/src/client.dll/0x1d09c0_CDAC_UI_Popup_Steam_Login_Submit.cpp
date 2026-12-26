// src: events "DACSteamLoginSubmitUsernamePassword", "DACSteamLoginSubmitSteamGuard" registered by the constructor
//      client.dll:0x1d0490; str "ConnectedToSteamWaitingForGC", "State", "Username", "Password", "SteamGuard"
#include "include/p10_dac_party_manager.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_popup_steam_login.h"
#include "source2/interfaces/ivengineclient2.h"

// src: public steam/steamclientpublic.h
enum EResult {
    k_EResultOK = 1,
    k_EResultFail = 2,
    k_EResultPending = 22,
};

inline int CDACPartyManager::LogOnToSteam(const char* pszUsername, const char* pszPassword, const char* pszCode) {
    IVEngineClient2* pEngineClient = g_pEngineClient;
    m_bReconnecting = true;
    int eResult = pEngineClient->SteamLogOn(pszUsername, pszPassword, m_bEmailCode ? pszCode : nullptr, m_bEmailCode ? nullptr : pszCode, true);
    return eResult == k_EResultOK ? k_EResultPending : eResult;
}

// client.dll:0x1d09c0
bool CDAC_UI_Popup_Steam_Login::OnSubmitUsernamePassword() {
    const char* pszUsername = m_pUsername->GetText();
    if (pszUsername && *pszUsername) {
        const char* pszPassword = m_pPassword->GetText();
        if (pszPassword && *pszPassword) {
            m_strUsername.Set(m_pUsername->GetText());
            m_strPassword.Set(m_pPassword->GetText());
            int eResult = GetDACPartyManager()->LogOnToSteam(m_pUsername->GetText(), m_pPassword->GetText(), nullptr);
            if (eResult == k_EResultOK)
                g_pDACUIMain->m_pPanel->AddClass("ConnectedToSteamWaitingForGC");
            else if (eResult == k_EResultFail)
                m_pPanel->SwitchClass("State", g_SymSteamLoginStateLoginFailed.Get());
            else
                m_pPanel->SwitchClass("State", g_SymSteamLoginStateWorking.Get());
        } else {
            FocusEntry("Password");
        }
    } else {
        FocusEntry("Username");
    }
    return true;
}

// client.dll:0x1d0bb0
bool CDAC_UI_Popup_Steam_Login::OnSubmitSteamGuard() {
    const char* pszCode = m_pSteamGuard->GetText();
    if (pszCode && *pszCode) {
        int eResult = GetDACPartyManager()->LogOnToSteam(m_strUsername.Get(), m_strPassword.Get(), m_pSteamGuard->GetText());
        if (eResult == k_EResultOK)
            g_pDACUIMain->m_pPanel->AddClass("ConnectedToSteamWaitingForGC");
        else if (eResult == k_EResultFail)
            m_pPanel->SwitchClass("State", g_SymSteamLoginStateLoginFailed.Get());
        else
            m_pPanel->SwitchClass("State", g_SymSteamLoginStateConnecting.Get());
    } else {
        FocusEntry("SteamGuard");
    }
    return true;
}
