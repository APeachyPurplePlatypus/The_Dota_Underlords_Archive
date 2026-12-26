#pragma once
// src: str ("DACLeaderboardEntryMuteClicked" @ 0xd30070, "DACReconnectLobby" @ 0xd30448, "DACShowCityCrawlChallenges" @ 0xd30500, "DACMatchMakingForceMatch" @ 0xd30598, "ExternalBrowserGoToFeedback" @ 0xd30790, "DACShowSeason1Intro" @ 0xd30888, ... (37 events))
//      client.dll:0x175e40..0x1afff0 (37 x 172 B)
// Canonical Panorama UI Leaderboard, Reconnect, Match Intro/Outro, Party, and BattlePass Progress zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACLeaderboardEntryMuteClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x175d40
extern panorama::IUIEvent* CreateUIEvent_DACReconnectLobby(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1780c0
extern panorama::IUIEvent* CreateUIEvent_DACShowCityCrawlChallenges(panorama::IUIPanelClient* pPanel); // src: client.dll:0x178270
extern panorama::IUIEvent* CreateUIEvent_DACMatchMakingForceMatch(panorama::IUIPanelClient* pPanel); // src: client.dll:0x178420
extern panorama::IUIEvent* CreateUIEvent_ExternalBrowserGoToFeedback(panorama::IUIPanelClient* pPanel); // src: client.dll:0x178610
extern panorama::IUIEvent* CreateUIEvent_DACShowSeason1Intro(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1787c0
extern panorama::IUIEvent* CreateUIEvent_DACOnSeason1IntroClosed(panorama::IUIPanelClient* pPanel); // src: client.dll:0x178970
extern panorama::IUIEvent* CreateUIEvent_DACShowEndingScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1844f0
extern panorama::IUIEvent* CreateUIEvent_DACMatchIntroFadeOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1846a0
extern panorama::IUIEvent* CreateUIEvent_DACPlayersDoneAnimating(panorama::IUIPanelClient* pPanel); // src: client.dll:0x184850
extern panorama::IUIEvent* CreateUIEvent_DACMatchIntroFinish(panorama::IUIPanelClient* pPanel); // src: client.dll:0x184a00
extern panorama::IUIEvent* CreateUIEvent_DACMatchOutroFinish(panorama::IUIPanelClient* pPanel); // src: client.dll:0x184bb0
extern panorama::IUIEvent* CreateUIEvent_DACProfileBuyEXP(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1869f0
extern panorama::IUIEvent* CreateUIEvent_DACToggleMuteStatus(panorama::IUIPanelClient* pPanel); // src: client.dll:0x186ba0
extern panorama::IUIEvent* CreateUIEvent_AsyncUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x198a20
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodeClear(panorama::IUIPanelClient* pPanel); // src: client.dll:0xeecc0
extern panorama::IUIEvent* CreateUIEvent_DACPartyInviteUsers(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf4980
extern panorama::IUIEvent* CreateUIEvent_DACPartyOpenParty(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf4a80
extern panorama::IUIEvent* CreateUIEvent_DACPartyCloseParty(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf4b80
extern panorama::IUIEvent* CreateUIEvent_DACCopyPartyCode(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf4c80
extern panorama::IUIEvent* CreateUIEvent_DACPopupInvitationAcceptedDone(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a4bc0
extern panorama::IUIEvent* CreateUIEvent_DACCreatePartyPreMatchDetails(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a4d70
extern panorama::IUIEvent* CreateUIEvent_DACCreateParty(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a4f20
extern panorama::IUIEvent* CreateUIEvent_DACJoinPartyCode(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a50d0
extern panorama::IUIEvent* CreateUIEvent_DACPopupJoinPartyCode(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a5460
extern panorama::IUIEvent* CreateUIEvent_DACPopupSetTeamName(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a5610
extern panorama::IUIEvent* CreateUIEvent_DACPopupClearTeamName(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a57c0
extern panorama::IUIEvent* CreateUIEvent_DACPartyCancelMM(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a5970
extern panorama::IUIEvent* CreateUIEvent_DACPartyRefresh(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a5b20
extern panorama::IUIEvent* CreateUIEvent_DACPartyInviteAccept(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1a9f30
extern panorama::IUIEvent* CreateUIEvent_DACPartyInviteReject(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1aa0e0
extern panorama::IUIEvent* CreateUIEvent_DACPartyMemberToggleType(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1aaae0
extern panorama::IUIEvent* CreateUIEvent_DACPartyMemberToggleReady(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1aac90
extern panorama::IUIEvent* CreateUIEvent_DACPartyMemberReportInvalidVersion(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1aae40
extern panorama::IUIEvent* CreateUIEvent_DACBattlepassProgressNextEvent(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ad580
extern panorama::IUIEvent* CreateUIEvent_DACBattlepassProgressComplete(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ad730
extern panorama::IUIEvent* CreateUIEvent_DACUserCompletedPurchase(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1afef0

panorama::IUIEvent* ParseUIEvent_DACLeaderboardEntryMuteClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x175e40
panorama::IUIEvent* ParseUIEvent_DACReconnectLobby(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1781c0
panorama::IUIEvent* ParseUIEvent_DACShowCityCrawlChallenges(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x178370
panorama::IUIEvent* ParseUIEvent_DACMatchMakingForceMatch(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x178520
panorama::IUIEvent* ParseUIEvent_ExternalBrowserGoToFeedback(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x178710
panorama::IUIEvent* ParseUIEvent_DACShowSeason1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1788c0
panorama::IUIEvent* ParseUIEvent_DACOnSeason1IntroClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x178a70
panorama::IUIEvent* ParseUIEvent_DACShowEndingScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1845f0
panorama::IUIEvent* ParseUIEvent_DACMatchIntroFadeOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1847a0
panorama::IUIEvent* ParseUIEvent_DACPlayersDoneAnimating(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x184950
panorama::IUIEvent* ParseUIEvent_DACMatchIntroFinish(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x184b00
panorama::IUIEvent* ParseUIEvent_DACMatchOutroFinish(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x184cb0
panorama::IUIEvent* ParseUIEvent_DACProfileBuyEXP(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x186af0
panorama::IUIEvent* ParseUIEvent_DACToggleMuteStatus(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x186ca0
panorama::IUIEvent* ParseUIEvent_AsyncUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x198b20
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeClear(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x19eed0
panorama::IUIEvent* ParseUIEvent_DACPartyInviteUsers(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a4700
panorama::IUIEvent* ParseUIEvent_DACPartyOpenParty(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a47b0
panorama::IUIEvent* ParseUIEvent_DACPartyCloseParty(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a4860
panorama::IUIEvent* ParseUIEvent_DACCopyPartyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a4910
panorama::IUIEvent* ParseUIEvent_DACPopupInvitationAcceptedDone(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a4cc0
panorama::IUIEvent* ParseUIEvent_DACCreatePartyPreMatchDetails(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a4e70
panorama::IUIEvent* ParseUIEvent_DACCreateParty(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a5020
panorama::IUIEvent* ParseUIEvent_DACJoinPartyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a51d0
panorama::IUIEvent* ParseUIEvent_DACPopupJoinPartyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a5560
panorama::IUIEvent* ParseUIEvent_DACPopupSetTeamName(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a5710
panorama::IUIEvent* ParseUIEvent_DACPopupClearTeamName(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a58c0
panorama::IUIEvent* ParseUIEvent_DACPartyCancelMM(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a5a70
panorama::IUIEvent* ParseUIEvent_DACPartyRefresh(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1a5c20
panorama::IUIEvent* ParseUIEvent_DACPartyInviteAccept(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1aa030
panorama::IUIEvent* ParseUIEvent_DACPartyInviteReject(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1aa1e0
panorama::IUIEvent* ParseUIEvent_DACPartyMemberToggleType(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1aabe0
panorama::IUIEvent* ParseUIEvent_DACPartyMemberToggleReady(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1aad90
panorama::IUIEvent* ParseUIEvent_DACPartyMemberReportInvalidVersion(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1aaf40
panorama::IUIEvent* ParseUIEvent_DACBattlepassProgressNextEvent(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ad680
panorama::IUIEvent* ParseUIEvent_DACBattlepassProgressComplete(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ad830
panorama::IUIEvent* ParseUIEvent_DACUserCompletedPurchase(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1afff0
