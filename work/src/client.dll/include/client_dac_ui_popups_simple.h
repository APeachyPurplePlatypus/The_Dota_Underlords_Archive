#pragma once
// Popups of the client whose constructor only loads a layout and registers handlers; each one is expanded in the function that
// shows it. src: RTTI and vtables in the comment of each class. guess: names of the handlers
#include "p8_event_registration.h"
#include "../../../include/source2/client_dac_ui_popup_rank_tier_desc.h"
#include "../../../include/source2/client_ui_popup.h"

extern panorama::CPanoramaSymbol g_Event_DACPartySelectTeamPopup;           // src: client.dll:0x10a91ac
extern panorama::CPanoramaSymbol g_Event_DACCancelUnderlordAbilityPopup;     // src: client.dll:0x10a9238
extern panorama::CPanoramaSymbol g_Event_DACPopupPatchIntroLaunchURL;       // src: client.dll:0x10a914c
extern panorama::CPanoramaSymbol g_Event_DACPuzzleVictoryReturnToCrawl;     // src: client.dll:0x10a91d4
extern panorama::CPanoramaSymbol g_Event_DACPuzzleVictoryReturnToDashboard; // src: client.dll:0x10a91d8
extern panorama::CPanoramaSymbol g_Event_DACTutorialStartBotGame;           // src: client.dll:0x10a90e4
extern panorama::CPanoramaSymbol g_Event_DACTutorialBackToDashboard;        // src: client.dll:0x10a90e8

// src: RTTI .?AVCDAC_UI_Popup_About_Duos@@ (vtable client.dll:0xd34858), 0x58 bytes, inline in 0x1ad440
class CDAC_UI_Popup_About_Duos : public CUI_Popup {
public:
    CDAC_UI_Popup_About_Duos(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_about_duos.xml", false, false);
    }
};

// src: RTTI .?AVCDAC_UI_Popup_Season0Intro@@ (vtable client.dll:0xd40ca8), 0x58 bytes, inline in 0x1c4220
class CDAC_UI_Popup_Season0Intro : public CUI_Popup {
public:
    CDAC_UI_Popup_Season0Intro(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_season_0_intro.xml", false, false);
    }
};

// src: RTTI .?AVCDAC_UI_Popup_JullIntro@@ (vtable client.dll:0xd3b888), 0x58 bytes, inline in 0x1c4380
class CDAC_UI_Popup_JullIntro : public CUI_Popup {
public:
    CDAC_UI_Popup_JullIntro(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_season_0_intro.xml", false, false);
        RegisterEventHandler(g_Event_DACPopupPatchIntroLaunchURL, this, this, &CDAC_UI_Popup_JullIntro::OnLaunchURL);
    }
    bool OnLaunchURL(); // src: client.dll:0x1c1e80
};

// src: RTTI .?AVCDAC_UI_Popup_Tutorialntro@@ (the name is shipped without the first I; vtable client.dll:0xd3ff10), inline in 0x1c4520
class CDAC_UI_Popup_Tutorialntro : public CUI_Popup {
public:
    CDAC_UI_Popup_Tutorialntro(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_tutorial_intro.xml", false, false);
    }
};

// src: RTTI .?AVCDAC_UI_Popup_GameModePicker@@ (vtable client.dll:0xd3cd10), 0x58 bytes, inline in 0x1c4680
class CDAC_UI_Popup_GameModePicker : public CUI_Popup {
public:
    CDAC_UI_Popup_GameModePicker(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_gamemode_picker.xml", false, false);
        RegisterForUnhandledEvent(g_Event_DACTutorialStartBotGame, this, &CDAC_UI_Popup_GameModePicker::OnTutorialStartBotGame);
        RegisterForUnhandledEvent(g_Event_DACTutorialBackToDashboard, this, &CDAC_UI_Popup_GameModePicker::OnTutorialBackToDashboard);
    }
    bool OnTutorialStartBotGame();    // src: client.dll:0x1ba430
    bool OnTutorialBackToDashboard(); // src: client.dll:0x1ba640
};

// src: RTTI .?AVCDAC_UI_Popup_PuzzleVictory@@ (vtable client.dll:0xd416e8), 0x58 bytes, inline in 0x1ccbc0 and 0x1c4860
class CDAC_UI_Popup_PuzzleVictory : public CUI_Popup {
public:
    CDAC_UI_Popup_PuzzleVictory(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_puzzle_victory.xml", false, false);
        RegisterForUnhandledEvent(g_Event_DACPuzzleVictoryReturnToCrawl, this, &CDAC_UI_Popup_PuzzleVictory::OnReturnToCrawl);
        RegisterForUnhandledEvent(g_Event_DACPuzzleVictoryReturnToDashboard, this, &CDAC_UI_Popup_PuzzleVictory::OnReturnToDashboard);
        AddClass("ShowVictory");
    }
    void PlayMusicStinger();    // src: client.dll:0x1ccb70 (slot 79) guess: name
    bool OnReturnToCrawl();     // src: client.dll:0x1cc950
    bool OnReturnToDashboard(); // src: client.dll:0x1ccaa0
};

class DACCancelUnderlordAbilityPopup {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0x1d30d0
};

// src: RTTI .?AVCDAC_UI_Popup_UnderlordAbility@@ (vtable client.dll:0xd3fc80), 0x58 bytes, inline in 0x1c3f90
class CDAC_UI_Popup_UnderlordAbility : public CUI_Popup {
public:
    CDAC_UI_Popup_UnderlordAbility(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_underlord_ability.xml", false, false);
        RegisterEventHandler(g_Event_DACCancelUnderlordAbilityPopup, this, this, &CDAC_UI_Popup_UnderlordAbility::OnCancel);
        SetOnCancel(DACCancelUnderlordAbilityPopup::MakeEvent(this));
    }
    bool OnCancel(); // src: client.dll:0x1d32c0
};

// src: RTTI .?AVCDAC_UI_Popup_HeroRotationIntro@@ (vtable client.dll:0xd3c558), 0x58 bytes, inline in 0x183860
class CDAC_UI_Popup_HeroRotationIntro : public CUI_Popup {
public:
    CDAC_UI_Popup_HeroRotationIntro(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_hero_rotation_intro.xml", false, false);
    }
};

// src: RTTI .?AVCDAC_UI_Popup_PartySelectTeam@@ (vtable client.dll:0xd3a6a0), 0x58 bytes, inline in 0x17e650
class CDAC_UI_Popup_PartySelectTeam : public CUI_Popup {
public:
    CDAC_UI_Popup_PartySelectTeam(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_party_select_team.xml", false, false);
        RegisterEventHandler(g_Event_DACPartySelectTeamPopup, this, this, &CDAC_UI_Popup_PartySelectTeam::OnSelectTeam);
    }
    bool OnSelectTeam(int nTeam); // src: client.dll:0x1c98e0 event "DACPartySelectTeamPopup"
};
