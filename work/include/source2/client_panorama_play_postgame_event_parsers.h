#pragma once
// src: str ("DACCityCrawlPrestige" @ 0xd09350, "DACShowMapPropEditor" @ 0xd17690, "DACMapPropEditorSaveAndExit" @ 0xd176e0, "DACMapPropEditorDiscardChanges" @ 0xd176c0, "DACMapPropEditorClearSelectedProp" @ 0xd17740, "DACShowPatchNotesPage" @ 0xd178a8, ... (26 events))
//      client.dll:0xa2fc0..0xd7cf0 (26 x 172 B)
// Canonical Panorama UI CityCrawl Prestige, MapPropEditor, PatchNotes, PlayMode, and PostGame zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACCityCrawlPrestige(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa2ec0
extern panorama::IUIEvent* CreateUIEvent_DACShowMapPropEditor(panorama::IUIPanelClient* pPanel); // src: client.dll:0xce0a0
extern panorama::IUIEvent* CreateUIEvent_DACMapPropEditorSaveAndExit(panorama::IUIPanelClient* pPanel); // src: client.dll:0xce250
extern panorama::IUIEvent* CreateUIEvent_DACMapPropEditorDiscardChanges(panorama::IUIPanelClient* pPanel); // src: client.dll:0xce400
extern panorama::IUIEvent* CreateUIEvent_DACMapPropEditorClearSelectedProp(panorama::IUIPanelClient* pPanel); // src: client.dll:0xce5b0
extern panorama::IUIEvent* CreateUIEvent_DACShowPatchNotesPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xcf670
extern panorama::IUIEvent* CreateUIEvent_DACSetStandardClassicMode(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd0cc0
extern panorama::IUIEvent* CreateUIEvent_DACPlayDisplayDuosTeammateOptions(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd1230
extern panorama::IUIEvent* CreateUIEvent_DACSetBotTeammate(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd1980
extern panorama::IUIEvent* CreateUIEvent_DACPlayViewSeasonInfo(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd2120
extern panorama::IUIEvent* CreateUIEvent_DACScrollingPageMouseOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd60d0
extern panorama::IUIEvent* CreateUIEvent_DACScrollingPageMouseOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd6280
extern panorama::IUIEvent* CreateUIEvent_DACShowPostGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd6430
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowRankProgressFinish(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd65e0
extern panorama::IUIEvent* CreateUIEvent_DACPostGameReturnToGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd6960
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowScoreboardPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd6b10
extern panorama::IUIEvent* CreateUIEvent_DACPostGameToggleScoreboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd6cc0
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowRankProgressPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd6e70
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowRankProgress(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd7020
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowRankProgressLevelChange(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd71d0
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowRankProgressNewRank(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd7380
extern panorama::IUIEvent* CreateUIEvent_DACPostGameMainMenu(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd7530
extern panorama::IUIEvent* CreateUIEvent_DACPostGamePlayAgain(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd76e0
extern panorama::IUIEvent* CreateUIEvent_DACPostGameReturnToCityCrawl(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd7890
extern panorama::IUIEvent* CreateUIEvent_DACPostGameShowRewards(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd7a40
extern panorama::IUIEvent* CreateUIEvent_DACPostGamePlayVO(panorama::IUIPanelClient* pPanel); // src: client.dll:0xd7bf0

panorama::IUIEvent* ParseUIEvent_DACCityCrawlPrestige(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2fc0
panorama::IUIEvent* ParseUIEvent_DACShowMapPropEditor(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xce1a0
panorama::IUIEvent* ParseUIEvent_DACMapPropEditorSaveAndExit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xce350
panorama::IUIEvent* ParseUIEvent_DACMapPropEditorDiscardChanges(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xce500
panorama::IUIEvent* ParseUIEvent_DACMapPropEditorClearSelectedProp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xce6b0
panorama::IUIEvent* ParseUIEvent_DACShowPatchNotesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xcf770
panorama::IUIEvent* ParseUIEvent_DACSetStandardClassicMode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd0dc0
panorama::IUIEvent* ParseUIEvent_DACPlayDisplayDuosTeammateOptions(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd1330
panorama::IUIEvent* ParseUIEvent_DACSetBotTeammate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd1a80
panorama::IUIEvent* ParseUIEvent_DACPlayViewSeasonInfo(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd2220
panorama::IUIEvent* ParseUIEvent_DACScrollingPageMouseOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd61d0
panorama::IUIEvent* ParseUIEvent_DACScrollingPageMouseOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd6380
panorama::IUIEvent* ParseUIEvent_DACShowPostGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd6530
panorama::IUIEvent* ParseUIEvent_DACPostGameShowRankProgressFinish(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd66e0
panorama::IUIEvent* ParseUIEvent_DACPostGameReturnToGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd6a60
panorama::IUIEvent* ParseUIEvent_DACPostGameShowScoreboardPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd6c10
panorama::IUIEvent* ParseUIEvent_DACPostGameToggleScoreboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd6dc0
panorama::IUIEvent* ParseUIEvent_DACPostGameShowRankProgressPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd6f70
panorama::IUIEvent* ParseUIEvent_DACPostGameShowRankProgress(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd7120
panorama::IUIEvent* ParseUIEvent_DACPostGameShowRankProgressLevelChange(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd72d0
panorama::IUIEvent* ParseUIEvent_DACPostGameShowRankProgressNewRank(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd7480
panorama::IUIEvent* ParseUIEvent_DACPostGameMainMenu(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd7630
panorama::IUIEvent* ParseUIEvent_DACPostGamePlayAgain(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd77e0
panorama::IUIEvent* ParseUIEvent_DACPostGameReturnToCityCrawl(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd7990
panorama::IUIEvent* ParseUIEvent_DACPostGameShowRewards(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd7b40
panorama::IUIEvent* ParseUIEvent_DACPostGamePlayVO(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xd7cf0
