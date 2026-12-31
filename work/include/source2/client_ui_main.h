#pragma once
// CDAC_UI_Main, the root panel of the dashboard.
// src: RTTI .?AVCDAC_UI_Main@@ (vtable client.dll:0xd27cb8), constructor client.dll:0x178ed0
//      (str "file://{resources}/layout/dac_ui_main.xml"), factory 0x178030 (0x158 bytes)
#include <stddef.h>
#include <stdint.h>
#include "client_sound_guid.h"
#include "panorama_panel2d.h"
#include "tier1/utlvector.h"

namespace panorama {
class IImageSourceRef;
}

class CDAC_UI_UnderlordScenePanel;

class CUI_PageManager;

// View from the +0x50 secondary interface. Constructor initializes the second
// vptr at +0x58 and stores the "PageManager" child at +0x88 (0x1792ab).
// src: guess - slot 0 at client.dll:0xd27c90 points to 0x17bdb0.
void UpdateHudModeDropdown(panorama::CPanel2D* pDropDown); // src: client.dll:0x181b50; guess: name
void ApplyHudModeSelection(panorama::CPanel2D* pDropDown); // src: client.dll:0x181cc0; guess: name

struct CDAC_UI_MainRefresh {
    virtual void RefreshPages();
    void* m_pOtherInterface;
    int m_nState60;
    int m_nState64;
    int m_nState68;
    bool m_bState6c; // guess: an autosave file exists (class "AutoSaveExists", client.dll:0x1800c4)
    bool m_bRefreshing;
    void* m_pChild70;
    void* m_pChild78;
    panorama::CPanel2D* m_pHudModeDropdown; // src: child id "HudModeDropdown" (0x179182)
    CUI_PageManager* m_pPageManager;
};
static_assert(offsetof(CDAC_UI_MainRefresh, m_pPageManager) == 0x38, "PageManager");

class CDAC_UI_Main : public panorama::CPanel2D {
public:
    CDAC_UI_Main(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x178ed0

    bool OnSteamReconnect();  // src: client.dll:0x17c900 event "DACSteamReconnect"
    bool OnSteamLogout();     // src: client.dll:0x17c960 event "DACSteamLogout"
    bool OnSwitchToGame();      // src: client.dll:0x17c0b0 event "DACSwitchToGame"
    bool OnSwitchToDashboard(); // src: client.dll:0x17c250 event "DACSwitchToDashboard"
    bool OnRewardPopupClosed(); // src: client.dll:0x182820 event "DACRewardPopupClosed"
    bool OnMaybeShowSeason1Intro(); // src: client.dll:0x182dc0 event "DACMaybeShowSeason1Intro"
    bool OnLeaveLobby();      // src: client.dll:0x17cc20 event "DACLeaveLobby"
    bool OnPartySelectTeam(); // src: client.dll:0x17e650 event "DACPartySelectTeam"
    bool ShowSeason1Intro();        // src: client.dll:0x183030; guess: name
    void PreloadImage(const char* pszURL); // src: client.dll:0x178d20 (the constructor passes 13 images of the dashboard); guess: name
    void StartIntroLogo();                 // src: client.dll:0x17ad90, str "-novid"; guess: name
    void UpdateMusic();             // src: client.dll:0x17c530 (stops the sound of +0x10c and starts one for the state of the match); guess: name
    void UpdateDevMMStatus();       // src: client.dll:0x17c640 (called by 0x0f6d40 after a new CMsgGCToClientDevMMStatus); guess: name
    bool OnNavigateForward(); // src: client.dll:0x182c60 event "DACNavigateForward"
    void StartLocalGame(const class CMsgClientToServerInitData& initData); // src: client.dll:0x17ef00; guess: name
    bool OnUpdateAutoSave(); // src: client.dll:0x180050 event "DACDeleteSaveGame"
    // src: client.dll:0x17e980 event "DropDownSelectionChanged"
    bool OnDropDownSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hDropDown);
    // src: client.dll:0x182560 event "PageManagerActivatedPage"; guess: the first two parameters (not used)
    bool OnPageManagerActivatedPage(const panorama::CPanelPtr<panorama::IUIPanel>& hManager, panorama::CPanel2D* pOldPage,
                                    panorama::CPanel2D* pPage);

    uint64_t m_aFields20[3];                         // +0x20..+0x38
    class CUI_PopupManager* m_pPopupManager;         // +0x38 guess: name (client.dll:0x1d1b8d parent of a popup, then AddPopup)
    uint64_t m_aFields40[2];                         // +0x40..+0x50
    CDAC_UI_MainRefresh m_Refresh;                   // +0x50..+0x90
    CDAC_UI_UnderlordScenePanel* m_pUnderlordPortrait; // +0x90 src: child id "UnderlordPortrait"
    class CDAC_DB_Control_Intro_Logo* m_pIntroLogo;   // +0x98 guess: name (panel classes "PlaybackClass", client.dll:0x17adc9)
    panorama::CPanel2D* m_pPlayButton; // +0xa0 guess: receives the Duos state and lock class at client.dll:0x0d3750
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgClientToServerInitData m_LastInitData;        // +0xa8 guess: name (client.dll:0x17ef00 keeps the data of the last local game)
#else
    uint64_t m_aFieldsA8[11];                         // +0xa8..+0x100 CMsgClientToServerInitData
#endif
    bool m_bCondensedLayout; // +0x100 guess: name (the HUD player icons use "ShowSynergiesCondensed" and one open tab when it is set)
    float m_flIntroStartTime;                         // +0x104 guess: name (Plat_FloatTime at the start of the intro, client.dll:0x17adaa)
    CWorldMapSoundGuid m_hIntroSound;                 // +0x108 guess: name (stopped when the intro starts again, client.dll:0x17ae1a)
    CWorldMapSoundGuid m_hMusic;                      // +0x10c guess: name (client.dll:0x17c62e)
    CUtlVector<panorama::IImageSourceRef*> m_vecPreloadedImages; // +0x110 guess: name (client.dll:0x178dca)
#ifdef PROTOBUF_dac_5fgcmessages_5fclient_2eproto__INCLUDED
    CMsgGCToClientDevMMStatus m_DevMMStatus;          // +0x128 guess: name (client.dll:0x0f6d40 merges the message into it)
#else
    uint64_t m_aFields128[6];                         // +0x128..+0x158 CMsgGCToClientDevMMStatus
#endif
};
static_assert(offsetof(CDAC_UI_Main, m_pUnderlordPortrait) == 0x90, "CDAC_UI_Main::m_pUnderlordPortrait");
static_assert(offsetof(CDAC_UI_Main, m_bCondensedLayout) == 0x100, "CDAC_UI_Main::m_bCondensedLayout");
static_assert(sizeof(CDAC_UI_Main) == 0x158, "CDAC_UI_Main size");

extern CDAC_UI_Main* g_pDACUIMain; // src: client.dll:0x1131b80 (stored by the constructor at 0x179086); guess: name
