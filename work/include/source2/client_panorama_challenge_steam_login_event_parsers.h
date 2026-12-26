#pragma once
// src: str ("ItemPopupSetPrevious" @ 0xd3e1c0, "ItemPopupSetNext" @ 0xd3e160, "DACPopupPatchIntroLaunchURL" @ 0xd3e3d0, "DACCancelLookingForMatch" @ 0xd3e478, "DACSelectAsActiveChallenge" @ 0xd3e900, "DACLaunchSelectedChallengePuzzle" @ 0xd3e8d8, ... (27 events))
//      client.dll:0x1c1180..0x1d03e0 (27 x 172 B)
// Canonical Panorama UI Item Popup, CityCrawl Challenges, PostGame/Reward Popups, and Steam Login zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_ItemPopupSetPrevious(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c1080
extern panorama::IUIEvent* CreateUIEvent_ItemPopupSetNext(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c1230
extern panorama::IUIEvent* CreateUIEvent_DACPopupPatchIntroLaunchURL(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c1cd0
extern panorama::IUIEvent* CreateUIEvent_DACCancelLookingForMatch(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c1fb0
extern panorama::IUIEvent* CreateUIEvent_DACSelectAsActiveChallenge(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c5090
extern panorama::IUIEvent* CreateUIEvent_DACLaunchSelectedChallengePuzzle(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c5240
extern panorama::IUIEvent* CreateUIEvent_DACLaunchIntroChallenge(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c53f0
extern panorama::IUIEvent* CreateUIEvent_DACConfirmCityKey(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c55a0
extern panorama::IUIEvent* CreateUIEvent_DACUseCityKey(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c5750
extern panorama::IUIEvent* CreateUIEvent_DACClaimChallenge(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c5900
extern panorama::IUIEvent* CreateUIEvent_DACLaunchSelectedChallengeStreetFight(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1c5ab0
extern panorama::IUIEvent* CreateUIEvent_DACPostGamePopupClaim(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cc440
extern panorama::IUIEvent* CreateUIEvent_DACPuzzleVictoryReturnToCrawl(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cc5f0
extern panorama::IUIEvent* CreateUIEvent_DACPuzzleVictoryReturnToDashboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cc7a0
extern panorama::IUIEvent* CreateUIEvent_DACRankPopupChangeRank(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ccf10
extern panorama::IUIEvent* CreateUIEvent_DACPopupRewardContinueOrClose(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cdf40
extern panorama::IUIEvent* CreateUIEvent_DACPopupRewardEquip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ce100
extern panorama::IUIEvent* CreateUIEvent_DACPopupRewardSkipAll(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ce2b0
extern panorama::IUIEvent* CreateUIEvent_DACPopupSeason1IntroPlayTrailer(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cf220
extern panorama::IUIEvent* CreateUIEvent_DACSteamLoginResultSteamGuard(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf5df0
extern panorama::IUIEvent* CreateUIEvent_DACSteamLoginStart(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cf8c0
extern panorama::IUIEvent* CreateUIEvent_DACSteamLoginHelp(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cfa70
extern panorama::IUIEvent* CreateUIEvent_DACSteamLoginCreateAccount(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cfc20
extern panorama::IUIEvent* CreateUIEvent_DACSteamLoginSubmitUsernamePassword(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cfdd0
extern panorama::IUIEvent* CreateUIEvent_DACSteamLoginSubmitSteamGuard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1cff80
extern panorama::IUIEvent* CreateUIEvent_DACCancelSteamLogin(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d0130
extern panorama::IUIEvent* CreateUIEvent_DACShowSteamPasswordClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1d02e0

panorama::IUIEvent* ParseUIEvent_ItemPopupSetPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c1180
panorama::IUIEvent* ParseUIEvent_ItemPopupSetNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c1330
panorama::IUIEvent* ParseUIEvent_DACPopupPatchIntroLaunchURL(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c1dd0
panorama::IUIEvent* ParseUIEvent_DACCancelLookingForMatch(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c20b0
panorama::IUIEvent* ParseUIEvent_DACSelectAsActiveChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c5190
panorama::IUIEvent* ParseUIEvent_DACLaunchSelectedChallengePuzzle(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c5340
panorama::IUIEvent* ParseUIEvent_DACLaunchIntroChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c54f0
panorama::IUIEvent* ParseUIEvent_DACConfirmCityKey(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c56a0
panorama::IUIEvent* ParseUIEvent_DACUseCityKey(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c5850
panorama::IUIEvent* ParseUIEvent_DACClaimChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c5a00
panorama::IUIEvent* ParseUIEvent_DACLaunchSelectedChallengeStreetFight(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1c5bb0
panorama::IUIEvent* ParseUIEvent_DACPostGamePopupClaim(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cc540
panorama::IUIEvent* ParseUIEvent_DACPuzzleVictoryReturnToCrawl(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cc6f0
panorama::IUIEvent* ParseUIEvent_DACPuzzleVictoryReturnToDashboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cc8a0
panorama::IUIEvent* ParseUIEvent_DACRankPopupChangeRank(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cd010
panorama::IUIEvent* ParseUIEvent_DACPopupRewardContinueOrClose(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ce040
panorama::IUIEvent* ParseUIEvent_DACPopupRewardEquip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ce200
panorama::IUIEvent* ParseUIEvent_DACPopupRewardSkipAll(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ce3b0
panorama::IUIEvent* ParseUIEvent_DACPopupSeason1IntroPlayTrailer(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cf320
panorama::IUIEvent* ParseUIEvent_DACSteamLoginResultSteamGuard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cf7b0
panorama::IUIEvent* ParseUIEvent_DACSteamLoginStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cf9c0
panorama::IUIEvent* ParseUIEvent_DACSteamLoginHelp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cfb70
panorama::IUIEvent* ParseUIEvent_DACSteamLoginCreateAccount(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cfd20
panorama::IUIEvent* ParseUIEvent_DACSteamLoginSubmitUsernamePassword(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1cfed0
panorama::IUIEvent* ParseUIEvent_DACSteamLoginSubmitSteamGuard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d0080
panorama::IUIEvent* ParseUIEvent_DACCancelSteamLogin(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d0230
panorama::IUIEvent* ParseUIEvent_DACShowSteamPasswordClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1d03e0
