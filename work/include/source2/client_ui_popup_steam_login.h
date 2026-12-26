#pragma once
// CDAC_UI_Popup_Steam_Login (client.dll): the Steam sign-in popup.
// src: RTTI .?AVCDAC_UI_Popup_Steam_Login@@ (vtable client.dll:0xd40788; bases CUI_Popup, CPanel2D), constructor
//      client.dll:0x1d0490 (str "PopupSteamLogin", "file://{resources}/layout/popups/popup_steam_login.xml",
//      child ids "Username", "Password", "SteamGuard"; nine handler registrations).
#include <stddef.h>
#include <stdint.h>
#include "client_ui_popup.h"
#include "panorama/lazy_symbol.h"
#include "tier1/utlstring.h"

extern panorama::CLazyPanoramaSymbol g_SymSteamLoginStateDefault; // src: client.dll:0x1147a5c; guess: name (class switched on "State" by 0x1d0920)

extern panorama::CLazyPanoramaSymbol g_SymSteamLoginStateSteamGuard; // src: client.dll:0x1147ae8; guess: name (class switched on "State" by 0x1d0d70)

// src: client.dll:0x19340 "StateLoginFailed", 0x19360 "StateWorking", 0x19380 "StateConnecting"
extern panorama::CLazyPanoramaSymbol g_SymSteamLoginStateLoginFailed; // src: client.dll:0x1147aec
extern panorama::CLazyPanoramaSymbol g_SymSteamLoginStateWorking;     // src: client.dll:0x1147b78
extern panorama::CLazyPanoramaSymbol g_SymSteamLoginStateConnecting;  // src: client.dll:0x1147b7c

class CDAC_UI_Popup_Steam_Login : public CUI_Popup {
public:
    virtual ~CDAC_UI_Popup_Steam_Login() override;

    bool OnResetState();       // src: client.dll:0x1d0920 (event symbol 0x10a9210); guess: name
    bool OnSteamGuardNeeded(); // src: client.dll:0x1d0d70 (event symbol 0x10a924c, unhandled-event registration); guess: name

    bool OnSubmitUsernamePassword();      // src: client.dll:0x1d09c0 event "DACSteamLoginSubmitUsernamePassword"
    bool OnSubmitSteamGuard();            // src: client.dll:0x1d0bb0 event "DACSteamLoginSubmitSteamGuard"
    bool OnResultFailed(int nErrorCode);  // src: client.dll:0x1d0e10 event "DACSteamLoginResultFailed"
    bool OnHelp();                        // src: client.dll:0x1d0f50 event "DACSteamLoginHelp"
    bool OnCreateAccount();               // src: client.dll:0x1d1090 event "DACSteamLoginCreateAccount"
    bool OnTextEntrySubmit(const panorama::CPanelPtr<panorama::IUIPanel>& hEntry); // src: client.dll:0x1d11b0 event "TextEntrySubmit" of the three entries

    // guess: name. Expanded in 0x1d09c0 and 0x1d0bb0.
    void FocusEntry(const char* pchID) {
        panorama::IUIPanel* pPanel = m_pPanel->FindChildInLayoutFile(pchID);
        if (pPanel) {
            panorama::CPanel2D* pEntry = static_cast<panorama::CPanel2D*>(pPanel->ClientPtr());
            if (pEntry && pEntry->m_pPanel->IsEnabled())
                pEntry->m_pPanel->SetFocus();
        }
    }

    panorama::CTextEntry* m_pUsername;   // +0x58 child "Username"
    panorama::CTextEntry* m_pPassword;   // +0x60 child "Password"
    panorama::CTextEntry* m_pSteamGuard; // +0x68 child "SteamGuard"
    void* m_pUnk70;                      // +0x70 constructor 0
    bool m_bUnk78;                       // +0x78 constructor 0
    bool m_bUnk79;                       // +0x79 constructor 0
    CUtlString m_strUsername;            // +0x80 the last submitted name and password (guess: names)
    CUtlString m_strPassword;            // +0x88
};
static_assert(offsetof(CDAC_UI_Popup_Steam_Login, m_pUsername) == 0x58, "CDAC_UI_Popup_Steam_Login::m_pUsername");
static_assert(offsetof(CDAC_UI_Popup_Steam_Login, m_strUsername) == 0x80, "CDAC_UI_Popup_Steam_Login::m_strUsername");
static_assert(sizeof(CDAC_UI_Popup_Steam_Login) == 0x90, "CDAC_UI_Popup_Steam_Login size");
