#pragma once
// src: str ("DACProfileBotMatchFilterChanged" @ 0xd115a0, "DACProfileLoadMoreMatches" @ 0xd115f8, "DACProfileCloseMatchStats" @ 0xd11638, "DACShowRewardsBattlePassPage" @ 0xd11b30, "DACShowSettingsPage" @ 0xd11c48, "DACSelectActiveUnderlord" @ 0xd11cf0, ... (30 events))
//      client.dll:0xdd810..0x11e340 (30 x 172 B)
// Canonical Panorama UI Profile, Settings, Zoo, PlayButton, Popups, ContextMenu, and DailyChallenge zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACProfileBotMatchFilterChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0xdd710
extern panorama::IUIEvent* CreateUIEvent_DACProfileLoadMoreMatches(panorama::IUIPanelClient* pPanel); // src: client.dll:0xdd8c0
extern panorama::IUIEvent* CreateUIEvent_DACProfileCloseMatchStats(panorama::IUIPanelClient* pPanel); // src: client.dll:0xddcb0
extern panorama::IUIEvent* CreateUIEvent_DACShowRewardsBattlePassPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe0ab0
extern panorama::IUIEvent* CreateUIEvent_DACShowSettingsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe19a0
extern panorama::IUIEvent* CreateUIEvent_DACSelectActiveUnderlord(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe20d0
extern panorama::IUIEvent* CreateUIEvent_DACShowZooPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe2ea0
extern panorama::IUIEvent* CreateUIEvent_DACShowTestMoviePopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe3060
extern panorama::IUIEvent* CreateUIEvent_DACZooShowPostGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe32b0
extern panorama::IUIEvent* CreateUIEvent_DACZooShowPostGameBattlepass(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe3460
extern panorama::IUIEvent* CreateUIEvent_DACChatLineContextMenuCooldownUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0xed930
extern panorama::IUIEvent* CreateUIEvent_DACMatchFormed(panorama::IUIPanelClient* pPanel); // src: client.dll:0xeeec0
extern panorama::IUIEvent* CreateUIEvent_DACPlayButtonUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0xef0c0
extern panorama::IUIEvent* CreateUIEvent_DACPlayButtonLaunchGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc5ec0
extern panorama::IUIEvent* CreateUIEvent_DACPlayButtonLaunchTraining(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf4e80
extern panorama::IUIEvent* CreateUIEvent_DACPlayButtonHandleSaveGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf5030
extern panorama::IUIEvent* CreateUIEvent_DACShowSettingsPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x112ec0
extern panorama::IUIEvent* CreateUIEvent_DACAvatarImageLoaded(panorama::IUIPanelClient* pPanel); // src: client.dll:0x113240
extern panorama::IUIEvent* CreateUIEvent_DACBattlepassLevelBuyPressed(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe09b0
extern panorama::IUIEvent* CreateUIEvent_DACShowGemsContextMenu(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1196b0
extern panorama::IUIEvent* CreateUIEvent_DACMouseOverGemContextMenu(panorama::IUIPanelClient* pPanel); // src: client.dll:0x119a70
extern panorama::IUIEvent* CreateUIEvent_DACMouseOutGemContextMenu(panorama::IUIPanelClient* pPanel); // src: client.dll:0x119c20
extern panorama::IUIEvent* CreateUIEvent_DACPartyShowContextMenu(panorama::IUIPanelClient* pPanel); // src: client.dll:0x119df0
extern panorama::IUIEvent* CreateUIEvent_DACDailyChallengeReroll(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11b500
extern panorama::IUIEvent* CreateUIEvent_DACDailyChallengeRerollSuccess(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11b6b0
extern panorama::IUIEvent* CreateUIEvent_DACDailyChallengeClaim(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11ba40
extern panorama::IUIEvent* CreateUIEvent_DACOnHeldInput(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11db30
extern panorama::IUIEvent* CreateUIEvent_DACTapTimerFinished(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11dee0
extern panorama::IUIEvent* CreateUIEvent_DACOnMouseOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11e090
extern panorama::IUIEvent* CreateUIEvent_DACOnMouseOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x11e240

panorama::IUIEvent* ParseUIEvent_DACProfileBotMatchFilterChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xdd810
panorama::IUIEvent* ParseUIEvent_DACProfileLoadMoreMatches(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xdd9c0
panorama::IUIEvent* ParseUIEvent_DACProfileCloseMatchStats(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xdddb0
panorama::IUIEvent* ParseUIEvent_DACShowRewardsBattlePassPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe0bb0
panorama::IUIEvent* ParseUIEvent_DACShowSettingsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe1aa0
panorama::IUIEvent* ParseUIEvent_DACSelectActiveUnderlord(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe21d0
panorama::IUIEvent* ParseUIEvent_DACShowZooPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe2fa0
panorama::IUIEvent* ParseUIEvent_DACShowTestMoviePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe3160
panorama::IUIEvent* ParseUIEvent_DACZooShowPostGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe33b0
panorama::IUIEvent* ParseUIEvent_DACZooShowPostGameBattlepass(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xe3560
panorama::IUIEvent* ParseUIEvent_DACChatLineContextMenuCooldownUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xeda30
panorama::IUIEvent* ParseUIEvent_DACMatchFormed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xeefc0
panorama::IUIEvent* ParseUIEvent_DACPlayButtonUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xef1c0
panorama::IUIEvent* ParseUIEvent_DACPlayButtonLaunchGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xef270
panorama::IUIEvent* ParseUIEvent_DACPlayButtonLaunchTraining(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xf4f80
panorama::IUIEvent* ParseUIEvent_DACPlayButtonHandleSaveGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xf5130
panorama::IUIEvent* ParseUIEvent_DACShowSettingsPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x112fc0
panorama::IUIEvent* ParseUIEvent_DACAvatarImageLoaded(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x113340
panorama::IUIEvent* ParseUIEvent_DACBattlepassLevelBuyPressed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x115870
panorama::IUIEvent* ParseUIEvent_DACShowGemsContextMenu(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1197b0
panorama::IUIEvent* ParseUIEvent_DACMouseOverGemContextMenu(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x119b70
panorama::IUIEvent* ParseUIEvent_DACMouseOutGemContextMenu(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x119d20
panorama::IUIEvent* ParseUIEvent_DACPartyShowContextMenu(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x119ef0
panorama::IUIEvent* ParseUIEvent_DACDailyChallengeReroll(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11b600
panorama::IUIEvent* ParseUIEvent_DACDailyChallengeRerollSuccess(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11b7b0
panorama::IUIEvent* ParseUIEvent_DACDailyChallengeClaim(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11bb40
panorama::IUIEvent* ParseUIEvent_DACOnHeldInput(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11dc30
panorama::IUIEvent* ParseUIEvent_DACTapTimerFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11dfe0
panorama::IUIEvent* ParseUIEvent_DACOnMouseOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11e190
panorama::IUIEvent* ParseUIEvent_DACOnMouseOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x11e340
