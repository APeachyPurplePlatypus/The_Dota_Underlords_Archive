// src: events "DACSteamLoginResultFailed", "DACSteamLoginHelp" registered by
//      the constructor client.dll:0x1d0490; str "FailMessage", "error_code", "#DAC_SteamLogIn_FailedPassword",
//      "#DAC_SteamLogIn_FailedGeneric", "LoginFailedOKButton", "https://help.steampowered.com/%s/wizard/HelpWithLogin"
#include "source2/client_platform_env_helpers.h"
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszA, const char* pszB); // src: tier0.dll!V_stricmp_fast
#include "source2/client_ui_popup_steam_login.h"
#include "source2/panorama/iuilocalization.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/language.h"

const int k_nSteamResultInvalidPassword = 5; // src: public steam/steamclientpublic.h k_EResultInvalidPassword

// client.dll:0x1d0e10
bool CDAC_UI_Popup_Steam_Login::OnResultFailed(int nErrorCode) {
    panorama::IUIPanel* pMessagePanel = m_pPanel->FindChildInLayoutFileRequired("FailMessage");
    panorama::CLabel* pMessage = pMessagePanel ? static_cast<panorama::CLabel*>(pMessagePanel->ClientPtr()) : nullptr;
    if (nErrorCode != k_nSteamResultInvalidPassword) {
        pMessage->SetDialogVariable("error_code", nErrorCode);
        pMessage->SetTextWithType("#DAC_SteamLogIn_FailedGeneric", 0);
    } else {
        pMessage->SetTextWithType("#DAC_SteamLogIn_FailedPassword", 0);
    }
    panorama::IUIPanel* pButtonPanel = m_pPanel->FindChildInLayoutFileRequired("LoginFailedOKButton");
    panorama::CPanel2D* pButton = pButtonPanel ? static_cast<panorama::CPanel2D*>(pButtonPanel->ClientPtr()) : nullptr;
    pButton->m_pPanel->SetFocus();
    m_pPanel->SwitchClass("State", g_SymSteamLoginStateLoginFailed.Get());
    return true;
}

// client.dll:0x1d0f50
bool CDAC_UI_Popup_Steam_Login::OnHelp() {
    const char* pszLanguage = GetLanguageISOName(PchLanguageToELanguage(panorama::UIEngine()->UILocalize()->GetLanguage()));
    CFmtStrN<256> strURL("https://help.steampowered.com/%s/wizard/HelpWithLogin", pszLanguage);
    ThreadShellExecuteEx("open", CFmtStrN<256>("https://help.steampowered.com/%s/wizard/HelpWithLogin", pszLanguage), nullptr, nullptr);
    return true;
}
