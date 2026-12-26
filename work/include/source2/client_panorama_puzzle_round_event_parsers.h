#pragma once
// src: str ("DACCancelUnderlordAbilityPopup" @ 0xd42c78, "GameActivate" @ 0xd47f70, "GameDeactivate" @ 0xd47f80, "GameUpdate" @ 0xd48048, "UIScenePanelReload" @ 0xd47f90, "DACPuzzleHistogramDataUpdated" @ 0xd45d20, ... (19 events))
//      client.dll:0x1d31d0..0x1eaee0 (19 x 172 B)
// Canonical Panorama UI Game Lifecycle, Puzzle Shop/Intro, and Round Start/Over zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACCancelUnderlordAbilityPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d30d0
extern panorama::IUIEvent* CreateUIEvent_GameActivate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d4f20
extern panorama::IUIEvent* CreateUIEvent_GameDeactivate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d50d0
extern panorama::IUIEvent* CreateUIEvent_GameUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d5280
extern panorama::IUIEvent* CreateUIEvent_UIScenePanelReload(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d5430
extern panorama::IUIEvent* CreateUIEvent_DACPuzzleHistogramDataUpdated(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d6cb0
extern panorama::IUIEvent* CreateUIEvent_DACPuzzleIntroBegin(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d9250
extern panorama::IUIEvent* CreateUIEvent_DACTogglePuzzleShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1daf90
extern panorama::IUIEvent* CreateUIEvent_DACOpenPuzzleShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1db140
extern panorama::IUIEvent* CreateUIEvent_DACClosePuzzleShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1db2f0
extern panorama::IUIEvent* CreateUIEvent_DACHideRoundOverScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1e6050
extern panorama::IUIEvent* CreateUIEvent_DACRoundOverFadeOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1e6200
extern panorama::IUIEvent* CreateUIEvent_DACShowRoundLevel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1e63b0
extern panorama::IUIEvent* CreateUIEvent_DACAddNextHero(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1e6560
extern panorama::IUIEvent* CreateUIEvent_DACShowRoundStartBanner(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ea490
extern panorama::IUIEvent* CreateUIEvent_DACRoundStartDismiss(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ea640
extern panorama::IUIEvent* CreateUIEvent_DACAddNextGoldPanel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ea890
extern panorama::IUIEvent* CreateUIEvent_DACRoundStartEnd(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1eaa40
extern panorama::IUIEvent* CreateUIEvent_DACRoundStartKill(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1eade0

panorama::IUIEvent* ParseUIEvent_DACCancelUnderlordAbilityPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d31d0
panorama::IUIEvent* ParseUIEvent_GameActivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d5020
panorama::IUIEvent* ParseUIEvent_GameDeactivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d51d0
panorama::IUIEvent* ParseUIEvent_GameUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d5380
panorama::IUIEvent* ParseUIEvent_UIScenePanelReload(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d5530
panorama::IUIEvent* ParseUIEvent_DACPuzzleHistogramDataUpdated(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d6db0
panorama::IUIEvent* ParseUIEvent_DACPuzzleIntroBegin(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d9350
panorama::IUIEvent* ParseUIEvent_DACTogglePuzzleShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1db090
panorama::IUIEvent* ParseUIEvent_DACOpenPuzzleShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1db240
panorama::IUIEvent* ParseUIEvent_DACClosePuzzleShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1db3f0
panorama::IUIEvent* ParseUIEvent_DACHideRoundOverScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1e6150
panorama::IUIEvent* ParseUIEvent_DACRoundOverFadeOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1e6300
panorama::IUIEvent* ParseUIEvent_DACShowRoundLevel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1e64b0
panorama::IUIEvent* ParseUIEvent_DACAddNextHero(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1e6660
panorama::IUIEvent* ParseUIEvent_DACShowRoundStartBanner(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ea590
panorama::IUIEvent* ParseUIEvent_DACRoundStartDismiss(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ea740
panorama::IUIEvent* ParseUIEvent_DACAddNextGoldPanel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ea990
panorama::IUIEvent* ParseUIEvent_DACRoundStartEnd(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1eab40
panorama::IUIEvent* ParseUIEvent_DACRoundStartKill(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1eaee0
