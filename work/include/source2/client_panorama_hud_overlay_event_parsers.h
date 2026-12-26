#pragma once
// src: str ("DACIntroStarted" @ 0xd2be48, "DACIntroFinished" @ 0xd2be30, "DACPuzzleIntroStarted" @ 0xd2be18, "DACPuzzleIntroFinished" @ 0xd2be00, "DACShowHudZoo" @ 0xd2be98, "DACHideHudZoo" @ 0xd2be88, ... (10 events))
//      client.dll:0x1368e0..0x1378f0 (10 x 172 B)
// Canonical Panorama UI HUD Intro, PuzzleIntro, Zoo Overlay, and MenuButtons zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACIntroStarted(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1367e0
extern panorama::IUIEvent* CreateUIEvent_DACIntroFinished(panorama::IUIPanelClient* pPanel); // src: client.dll:0x136990
extern panorama::IUIEvent* CreateUIEvent_DACPuzzleIntroStarted(panorama::IUIPanelClient* pPanel); // src: client.dll:0x136b40
extern panorama::IUIEvent* CreateUIEvent_DACPuzzleIntroFinished(panorama::IUIPanelClient* pPanel); // src: client.dll:0x136cf0
extern panorama::IUIEvent* CreateUIEvent_DACShowHudZoo(panorama::IUIPanelClient* pPanel); // src: client.dll:0x136ea0
extern panorama::IUIEvent* CreateUIEvent_DACHideHudZoo(panorama::IUIPanelClient* pPanel); // src: client.dll:0x137050
extern panorama::IUIEvent* CreateUIEvent_DACHudUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x137200
extern panorama::IUIEvent* CreateUIEvent_DACShowMenuButtons(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1373b0
extern panorama::IUIEvent* CreateUIEvent_DACToggleMenuButtons(panorama::IUIPanelClient* pPanel); // src: client.dll:0x137560
extern panorama::IUIEvent* CreateUIEvent_DACHideMenuButtons(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1377f0

panorama::IUIEvent* ParseUIEvent_DACIntroStarted(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1368e0
panorama::IUIEvent* ParseUIEvent_DACIntroFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x136a90
panorama::IUIEvent* ParseUIEvent_DACPuzzleIntroStarted(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x136c40
panorama::IUIEvent* ParseUIEvent_DACPuzzleIntroFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x136df0
panorama::IUIEvent* ParseUIEvent_DACShowHudZoo(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x136fa0
panorama::IUIEvent* ParseUIEvent_DACHideHudZoo(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x137150
panorama::IUIEvent* ParseUIEvent_DACHudUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x137300
panorama::IUIEvent* ParseUIEvent_DACShowMenuButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1374b0
panorama::IUIEvent* ParseUIEvent_DACToggleMenuButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x137660
panorama::IUIEvent* ParseUIEvent_DACHideMenuButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1378f0
