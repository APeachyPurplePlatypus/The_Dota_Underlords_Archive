#pragma once
// src: str ("DACInventoryMouseOver" @ 0xd2f410, "DACInventoryMouseOut" @ 0xd2f3f8, "DACInventoryDigitalNavigateOver" @ 0xd2f3d8, "DACInventoryDigitalNavigateHover" @ 0xd2f4d8, "DACInventoryItemPlacementDigitalNavigateSelect" @ 0xd2f4a8, "DACInventoryItemPlacementDigitalNavigateCancel" @ 0xd2f448, ... (35 events))
//      client.dll:0x148dd0..0x14de40 (35 x 172 B)
// Canonical Panorama UI Inventory, Pause/Step, Debug Controls, SearchFilter, and EndGame zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACInventoryMouseOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0x148cd0
extern panorama::IUIEvent* CreateUIEvent_DACInventoryMouseOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x148e80
extern panorama::IUIEvent* CreateUIEvent_DACInventoryDigitalNavigateOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0x149030
extern panorama::IUIEvent* CreateUIEvent_DACInventoryDigitalNavigateHover(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1491e0
extern panorama::IUIEvent* CreateUIEvent_DACInventoryItemPlacementDigitalNavigateSelect(panorama::IUIPanelClient* pPanel); // src: client.dll:0x149390
extern panorama::IUIEvent* CreateUIEvent_DACInventoryItemPlacementDigitalNavigateCancel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x149540
extern panorama::IUIEvent* CreateUIEvent_DACInventoryItemPlacementDigitalNavigateStart(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1496f0
extern panorama::IUIEvent* CreateUIEvent_DACInventoryItemPlacementDigitalNavigateUnequip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x149ab0
extern panorama::IUIEvent* CreateUIEvent_DACInventoryItemActivate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x149e40
extern panorama::IUIEvent* CreateUIEvent_DACLeaderboardReset(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14a200
extern panorama::IUIEvent* CreateUIEvent_DACHideMatchOverScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14a3d0
extern panorama::IUIEvent* CreateUIEvent_DACPauseGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14a800
extern panorama::IUIEvent* CreateUIEvent_DACResumeGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14a9b0
extern panorama::IUIEvent* CreateUIEvent_DACTogglePauseGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14ab60
extern panorama::IUIEvent* CreateUIEvent_DACStepForward(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14ad10
extern panorama::IUIEvent* CreateUIEvent_DACDebugCombatBackToSetup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14b3d0
extern panorama::IUIEvent* CreateUIEvent_DACDebugRestartMatch(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14b580
extern panorama::IUIEvent* CreateUIEvent_DACDebugResetTalentsForSelected(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14b730
extern panorama::IUIEvent* CreateUIEvent_DACDebugClearBoard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14b8e0
extern panorama::IUIEvent* CreateUIEvent_DACDebugCopyShareCode(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14ba90
extern panorama::IUIEvent* CreateUIEvent_DACDebugPasteShareCode(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14bc40
extern panorama::IUIEvent* CreateUIEvent_DACDebugGiveHero(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14bdf0
extern panorama::IUIEvent* CreateUIEvent_DACDebugGiveItem(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14bfa0
extern panorama::IUIEvent* CreateUIEvent_DACDebugResetHostTimescale(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14c510
extern panorama::IUIEvent* CreateUIEvent_DACDebugGiveAllGems(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14c6c0
extern panorama::IUIEvent* CreateUIEvent_DACDebugGiveUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14cd80
extern panorama::IUIEvent* CreateUIEvent_DACDebugMenuClosed(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14cf30
extern panorama::IUIEvent* CreateUIEvent_DACDebugSetAwayTeamBot(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14d0e0
extern panorama::IUIEvent* CreateUIEvent_DACDebugSetHomeTeamBot(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14d290
extern panorama::IUIEvent* CreateUIEvent_DACFocusSearchFilter(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14d440
extern panorama::IUIEvent* CreateUIEvent_DACClearSearchFilter(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14d5f0
extern panorama::IUIEvent* CreateUIEvent_DACDismissDeathPanel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14d7a0
extern panorama::IUIEvent* CreateUIEvent_DACToggleFlipBoard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14d950
extern panorama::IUIEvent* CreateUIEvent_DACUpdateBatteryIndicator(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14db90
extern panorama::IUIEvent* CreateUIEvent_DACFinishEndGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x14dd40

panorama::IUIEvent* ParseUIEvent_DACInventoryMouseOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x148dd0
panorama::IUIEvent* ParseUIEvent_DACInventoryMouseOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x148f80
panorama::IUIEvent* ParseUIEvent_DACInventoryDigitalNavigateOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x149130
panorama::IUIEvent* ParseUIEvent_DACInventoryDigitalNavigateHover(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1492e0
panorama::IUIEvent* ParseUIEvent_DACInventoryItemPlacementDigitalNavigateSelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x149490
panorama::IUIEvent* ParseUIEvent_DACInventoryItemPlacementDigitalNavigateCancel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x149640
panorama::IUIEvent* ParseUIEvent_DACInventoryItemPlacementDigitalNavigateStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1497f0
panorama::IUIEvent* ParseUIEvent_DACInventoryItemPlacementDigitalNavigateUnequip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x149bb0
panorama::IUIEvent* ParseUIEvent_DACInventoryItemActivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x149f40
panorama::IUIEvent* ParseUIEvent_DACLeaderboardReset(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14a300
panorama::IUIEvent* ParseUIEvent_DACHideMatchOverScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14a4d0
panorama::IUIEvent* ParseUIEvent_DACPauseGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14a900
panorama::IUIEvent* ParseUIEvent_DACResumeGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14aab0
panorama::IUIEvent* ParseUIEvent_DACTogglePauseGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14ac60
panorama::IUIEvent* ParseUIEvent_DACStepForward(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14ae10
panorama::IUIEvent* ParseUIEvent_DACDebugCombatBackToSetup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14b4d0
panorama::IUIEvent* ParseUIEvent_DACDebugRestartMatch(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14b680
panorama::IUIEvent* ParseUIEvent_DACDebugResetTalentsForSelected(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14b830
panorama::IUIEvent* ParseUIEvent_DACDebugClearBoard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14b9e0
panorama::IUIEvent* ParseUIEvent_DACDebugCopyShareCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14bb90
panorama::IUIEvent* ParseUIEvent_DACDebugPasteShareCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14bd40
panorama::IUIEvent* ParseUIEvent_DACDebugGiveHero(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14bef0
panorama::IUIEvent* ParseUIEvent_DACDebugGiveItem(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14c0a0
panorama::IUIEvent* ParseUIEvent_DACDebugResetHostTimescale(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14c610
panorama::IUIEvent* ParseUIEvent_DACDebugGiveAllGems(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14c7c0
panorama::IUIEvent* ParseUIEvent_DACDebugGiveUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14ce80
panorama::IUIEvent* ParseUIEvent_DACDebugMenuClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14d030
panorama::IUIEvent* ParseUIEvent_DACDebugSetAwayTeamBot(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14d1e0
panorama::IUIEvent* ParseUIEvent_DACDebugSetHomeTeamBot(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14d390
panorama::IUIEvent* ParseUIEvent_DACFocusSearchFilter(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14d540
panorama::IUIEvent* ParseUIEvent_DACClearSearchFilter(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14d6f0
panorama::IUIEvent* ParseUIEvent_DACDismissDeathPanel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14d8a0
panorama::IUIEvent* ParseUIEvent_DACToggleFlipBoard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14da50
panorama::IUIEvent* ParseUIEvent_DACUpdateBatteryIndicator(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14dc90
panorama::IUIEvent* ParseUIEvent_DACFinishEndGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x14de40
