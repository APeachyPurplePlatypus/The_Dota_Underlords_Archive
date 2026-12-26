#pragma once
// src: str ("DACShowSocialPanel" @ 0xd16de8, "DACHomeIOSMute" @ 0xd16ea0, "DACMatchTypeSelect" @ 0xd16e40, "DACEditBoardProps" @ 0xd17348, "DACShowLoadoutPage" @ 0xd172d0, "DACQuitApp" @ 0xd16e18, ... (9 events))
//      client.dll:0xc7c40..0xc8f60 (9 x 172 B)
// Canonical Panorama UI Home, Social, Match, and Quit zero-argument event string parsers
// (reads panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACShowSocialPanel(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc7b40
extern panorama::IUIEvent* CreateUIEvent_DACHomeIOSMute(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc7cf0
extern panorama::IUIEvent* CreateUIEvent_DACMatchTypeSelect(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc7ea0
extern panorama::IUIEvent* CreateUIEvent_DACEditBoardProps(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc8330
extern panorama::IUIEvent* CreateUIEvent_DACShowLoadoutPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc86e0
extern panorama::IUIEvent* CreateUIEvent_DACQuitApp(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc8950
extern panorama::IUIEvent* CreateUIEvent_DACQuitAppConfirmed(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc8b00
extern panorama::IUIEvent* CreateUIEvent_DACBotDifficultySelect(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc8cb0
extern panorama::IUIEvent* CreateUIEvent_DACShowTalentInfoPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc8e60

panorama::IUIEvent* ParseUIEvent_DACShowSocialPanel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc7c40
panorama::IUIEvent* ParseUIEvent_DACHomeIOSMute(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc7df0
panorama::IUIEvent* ParseUIEvent_DACMatchTypeSelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc7fa0
panorama::IUIEvent* ParseUIEvent_DACEditBoardProps(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc8430
panorama::IUIEvent* ParseUIEvent_DACShowLoadoutPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc87e0
panorama::IUIEvent* ParseUIEvent_DACQuitApp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc8a50
panorama::IUIEvent* ParseUIEvent_DACQuitAppConfirmed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc8c00
panorama::IUIEvent* ParseUIEvent_DACBotDifficultySelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc8db0
panorama::IUIEvent* ParseUIEvent_DACShowTalentInfoPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc8f60
