#pragma once
// src: RTTI .?AVCDAC_UI_Popup_GameMode_Intro@@ (vtable client.dll:0xd3d230), 0x58 bytes; the constructor is expanded in the
//      match state handler of CDAC_UI_PuzzleIntro (client.dll:0x1d9440)
#include "client_ui_popup.h"

class CDAC_UI_Popup_GameMode_Intro : public CUI_Popup {
public:
    CDAC_UI_Popup_GameMode_Intro(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_gamemode_intro.xml", false, false);
        m_pPanel->AddClass("ShowIntro");
    }
    virtual ~CDAC_UI_Popup_GameMode_Intro();
};
static_assert(sizeof(CDAC_UI_Popup_GameMode_Intro) == 0x58, "CDAC_UI_Popup_GameMode_Intro size");
