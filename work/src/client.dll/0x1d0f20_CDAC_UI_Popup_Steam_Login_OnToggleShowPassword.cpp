// src: RTTI .?AVCDAC_UI_Popup_Steam_Login@@ (handler registered by ctor client.dll:0x1d0490 at 0x1d06b8)
#include "source2/client_ui_popup_steam_login.h"

void CTextEntry_SetInputMode(panorama::CTextEntry* pEntry, int nMode); // src: client.dll:0xb71530; guess: name

// src: guess - CDAC_UI_Popup_Steam_Login::OnToggleShowPassword (client.dll:0x1d0f20)
bool CDAC_UI_Popup_Steam_Login_OnToggleShowPassword(CDAC_UI_Popup_Steam_Login* pPopup) {
    pPopup->m_bUnk78 = !pPopup->m_bUnk78;
    CTextEntry_SetInputMode(pPopup->m_pPassword, pPopup->m_bUnk78 ? 0 : 2);
    return true;
}
