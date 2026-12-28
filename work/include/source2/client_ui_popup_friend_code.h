#pragma once
// src: RTTI .?AVCDAC_UI_Popup_FriendCode@@, constructor client.dll:0x1b44c0. guess: member and method names
#include <stddef.h>
#include <stdint.h>

#include "client_ui_popup.h"

class CDAC_UI_Popup_FriendCode : public CUI_Popup {
public:
    bool OnCopyCode();          // src: client.dll:0x1b4880 event "DACPopupFriendCodeReconnectCopyCode"
    bool OnCodeTextChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel);   // src: client.dll:0x1b51d0
    bool OnGenerateCode();      // src: client.dll:0x1b4a70, str "CDAC_UI_Popup_FriendCode::OnGenerateCode::Get"
    void UpdateDisplay();       // src: client.dll:0x1b4fa0; guess: name
    bool HasCompleteCode();     // src: client.dll:0x1b5360

    panorama::CTextEntry* m_pCodeEntry;  // +0x58 child "FriendCodeEntry"
    panorama::CPanel2D* m_pAcceptButton; // +0x60 enabled while the code is complete
    int32_t m_eState;                    // +0x68 2 while the own code is shown
    uint64_t m_ulFriendCode;             // +0x70
};
static_assert(offsetof(CDAC_UI_Popup_FriendCode, m_pAcceptButton) == 0x60, "CDAC_UI_Popup_FriendCode::m_pAcceptButton");
static_assert(offsetof(CDAC_UI_Popup_FriendCode, m_ulFriendCode) == 0x70, "CDAC_UI_Popup_FriendCode::m_ulFriendCode");
