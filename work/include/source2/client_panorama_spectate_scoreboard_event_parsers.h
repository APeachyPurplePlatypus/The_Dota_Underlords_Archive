#pragma once
// src: str ("DACReturnFromSpectating" @ 0xd2bf30, "DACShowHeropediaPopup" @ 0xd2c028, "DACSpectatePlayerOpponent" @ 0xd2bfc8, "DACSpectatePlayerAwayGame" @ 0xd2bfa8, "DACSpectateTeammate" @ 0xd2bf90, "DACMatchWaitingForPlayers" @ 0xd2c1f0, ... (30 events))
//      client.dll:0x138050..0x13fae0 (30 x 172 B)
// Canonical Panorama UI Spectate, HUD Tabs, Scoreboard, BattlePassProgress, DPSBar, and EquipControl zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACReturnFromSpectating(panorama::IUIPanelClient* pPanel); // src: client.dll:0x137f50
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138100
extern panorama::IUIEvent* CreateUIEvent_DACSpectatePlayerOpponent(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1382b0
extern panorama::IUIEvent* CreateUIEvent_DACSpectatePlayerAwayGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138460
extern panorama::IUIEvent* CreateUIEvent_DACSpectateTeammate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138610
extern panorama::IUIEvent* CreateUIEvent_DACMatchWaitingForPlayers(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1387c0
extern panorama::IUIEvent* CreateUIEvent_DACShowSynergiesTab(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138970
extern panorama::IUIEvent* CreateUIEvent_DACShowItemsTab(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138b20
extern panorama::IUIEvent* CreateUIEvent_DACShowTalentsTab(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138cd0
extern panorama::IUIEvent* CreateUIEvent_DACShowBattleStatsTab(panorama::IUIPanelClient* pPanel); // src: client.dll:0x138e80
extern panorama::IUIEvent* CreateUIEvent_DACShowLeaderboardTab(panorama::IUIPanelClient* pPanel); // src: client.dll:0x139030
extern panorama::IUIEvent* CreateUIEvent_DACShowUnderlordTalentSelector(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1391e0
extern panorama::IUIEvent* CreateUIEvent_DACEnableBattleStats(panorama::IUIPanelClient* pPanel); // src: client.dll:0x139390
extern panorama::IUIEvent* CreateUIEvent_DACBoardClick(panorama::IUIPanelClient* pPanel); // src: client.dll:0x139fb0
extern panorama::IUIEvent* CreateUIEvent_DACClosePopOvers(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13a160
extern panorama::IUIEvent* CreateUIEvent_DACHudCancel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13a310
extern panorama::IUIEvent* CreateUIEvent_DACChatTextSubmitted(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13a6a0
extern panorama::IUIEvent* CreateUIEvent_DACHUDLoseInput(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13a850
extern panorama::IUIEvent* CreateUIEvent_DACShowScoreboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13ac70
extern panorama::IUIEvent* CreateUIEvent_DACHideScoreboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13ae20
extern panorama::IUIEvent* CreateUIEvent_DACToggleScoreboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13afd0
extern panorama::IUIEvent* CreateUIEvent_DACShowBattlePassProgress(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13b180
extern panorama::IUIEvent* CreateUIEvent_DACHideBattlePassProgress(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13b330
extern panorama::IUIEvent* CreateUIEvent_DACDPSBarRotate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13c250
extern panorama::IUIEvent* CreateUIEvent_DACDPSShowPlayer(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13c400
extern panorama::IUIEvent* CreateUIEvent_DACDPSShowEnemy(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13c5b0
extern panorama::IUIEvent* CreateUIEvent_DACDPSChartMouseOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13c760
extern panorama::IUIEvent* CreateUIEvent_DACDPSChartMouseOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13c910
extern panorama::IUIEvent* CreateUIEvent_DACEquipControlPageLeft(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13f830
extern panorama::IUIEvent* CreateUIEvent_DACEquipControlPageRight(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13f9e0

panorama::IUIEvent* ParseUIEvent_DACReturnFromSpectating(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138050
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138200
panorama::IUIEvent* ParseUIEvent_DACSpectatePlayerOpponent(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1383b0
panorama::IUIEvent* ParseUIEvent_DACSpectatePlayerAwayGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138560
panorama::IUIEvent* ParseUIEvent_DACSpectateTeammate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138710
panorama::IUIEvent* ParseUIEvent_DACMatchWaitingForPlayers(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1388c0
panorama::IUIEvent* ParseUIEvent_DACShowSynergiesTab(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138a70
panorama::IUIEvent* ParseUIEvent_DACShowItemsTab(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138c20
panorama::IUIEvent* ParseUIEvent_DACShowTalentsTab(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138dd0
panorama::IUIEvent* ParseUIEvent_DACShowBattleStatsTab(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x138f80
panorama::IUIEvent* ParseUIEvent_DACShowLeaderboardTab(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x139130
panorama::IUIEvent* ParseUIEvent_DACShowUnderlordTalentSelector(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1392e0
panorama::IUIEvent* ParseUIEvent_DACEnableBattleStats(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x139490
panorama::IUIEvent* ParseUIEvent_DACBoardClick(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13a0b0
panorama::IUIEvent* ParseUIEvent_DACClosePopOvers(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13a260
panorama::IUIEvent* ParseUIEvent_DACHudCancel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13a410
panorama::IUIEvent* ParseUIEvent_DACChatTextSubmitted(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13a7a0
panorama::IUIEvent* ParseUIEvent_DACHUDLoseInput(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13a950
panorama::IUIEvent* ParseUIEvent_DACShowScoreboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13ad70
panorama::IUIEvent* ParseUIEvent_DACHideScoreboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13af20
panorama::IUIEvent* ParseUIEvent_DACToggleScoreboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13b0d0
panorama::IUIEvent* ParseUIEvent_DACShowBattlePassProgress(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13b280
panorama::IUIEvent* ParseUIEvent_DACHideBattlePassProgress(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13b430
panorama::IUIEvent* ParseUIEvent_DACDPSBarRotate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13c350
panorama::IUIEvent* ParseUIEvent_DACDPSShowPlayer(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13c500
panorama::IUIEvent* ParseUIEvent_DACDPSShowEnemy(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13c6b0
panorama::IUIEvent* ParseUIEvent_DACDPSChartMouseOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13c860
panorama::IUIEvent* ParseUIEvent_DACDPSChartMouseOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13ca10
panorama::IUIEvent* ParseUIEvent_DACEquipControlPageLeft(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13f930
panorama::IUIEvent* ParseUIEvent_DACEquipControlPageRight(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x13fae0
