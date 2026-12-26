#pragma once
// src: RTTI .?AVCDAC_UI_Popup_Support_Grant@@ (vtable client.dll:0xd404f8), 0x60 bytes; the constructor is expanded in the
//      console command dac_support_grant... (client.dll:0x1d1b60)
#include "client_ui_popup.h"

class CDAC_UI_Popup_Support_Grant : public CUI_Popup {
public:
    CDAC_UI_Popup_Support_Grant(panorama::CPanel2D* pParent, const char* pchPanelID)
        : CUI_Popup(pParent, pchPanelID, nullptr), m_bTest(false)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_support_grant.xml", false, false);
    }
    virtual ~CDAC_UI_Popup_Support_Grant();

    void SetGrant(int nCredits, const char* pszDescription); // src: client.dll:0x1d1560; guess: name

    bool m_bTest; // +0x58 guess: name; set by the test command
};
static_assert(offsetof(CDAC_UI_Popup_Support_Grant, m_bTest) == 0x58, "CDAC_UI_Popup_Support_Grant::m_bTest");
static_assert(sizeof(CDAC_UI_Popup_Support_Grant) == 0x60, "CDAC_UI_Popup_Support_Grant size");
