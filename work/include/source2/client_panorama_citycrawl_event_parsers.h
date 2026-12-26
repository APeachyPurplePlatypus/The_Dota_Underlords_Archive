#pragma once
// src: str ("DACChallengePopupClosed" @ 0xd092b8, "DACShowChallengeWorldMapPage" @ 0xd09380, "DACChallengeWorldMapHideClaimPopup" @ 0xd09000, "DACChallengeWorldMapHideChallengePopup" @ 0xd09050, "DACChallengeWorldMapToggleClaimMode" @ 0xd09078, "DACChallengeWorldMapDevBuildings" @ 0xd090a0, ... (20 events))
//      client.dll:0xa0590..0xa3170 (20 x 172 B)
// Canonical Panorama UI CityCrawl and Challenge World Map zero-argument event string parsers
// (reads panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACChallengePopupClosed(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa0490
extern panorama::IUIEvent* CreateUIEvent_DACShowChallengeWorldMapPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa0640
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapHideClaimPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa0b70
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapHideChallengePopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa0e20
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapToggleClaimMode(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa0fd0
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapDevBuildings(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa1180
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapDevGetAKey(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa1330
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapDevZoneRewardPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa14e0
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapDevPrestigePopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa1690
extern panorama::IUIEvent* CreateUIEvent_DACChallengeMapToggleLegend(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa1840
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapReset(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa19f0
extern panorama::IUIEvent* CreateUIEvent_DACChallengeWorldMapHideChallenge(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa1f60
extern panorama::IUIEvent* CreateUIEvent_DACToggleStreetFightInventory(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa2110
extern panorama::IUIEvent* CreateUIEvent_DACCityCrawlMapUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa22c0
extern panorama::IUIEvent* CreateUIEvent_DACShowCityCrawlIntro(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa2470
extern panorama::IUIEvent* CreateUIEvent_DACChallengeMapVideoOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa2620
extern panorama::IUIEvent* CreateUIEvent_DACChallengeMapZoomToIntroNodes(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa27d0
extern panorama::IUIEvent* CreateUIEvent_DACGoToBattlePassPurchase(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa2980
extern panorama::IUIEvent* CreateUIEvent_DACCityCrawlCompleteEverything(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa2d10
extern panorama::IUIEvent* CreateUIEvent_DACZoomToPrestige(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa3070

panorama::IUIEvent* ParseUIEvent_DACChallengePopupClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa0590
panorama::IUIEvent* ParseUIEvent_DACShowChallengeWorldMapPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa0740
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapHideClaimPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa0c70
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapHideChallengePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa0f20
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapToggleClaimMode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa10d0
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevBuildings(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa1280
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevGetAKey(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa1430
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevZoneRewardPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa15e0
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevPrestigePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa1790
panorama::IUIEvent* ParseUIEvent_DACChallengeMapToggleLegend(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa1940
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapReset(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa1af0
panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapHideChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2060
panorama::IUIEvent* ParseUIEvent_DACToggleStreetFightInventory(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2210
panorama::IUIEvent* ParseUIEvent_DACCityCrawlMapUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa23c0
panorama::IUIEvent* ParseUIEvent_DACShowCityCrawlIntro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2570
panorama::IUIEvent* ParseUIEvent_DACChallengeMapVideoOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2720
panorama::IUIEvent* ParseUIEvent_DACChallengeMapZoomToIntroNodes(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa28d0
panorama::IUIEvent* ParseUIEvent_DACGoToBattlePassPurchase(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2a80
panorama::IUIEvent* ParseUIEvent_DACCityCrawlCompleteEverything(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa2e10
panorama::IUIEvent* ParseUIEvent_DACZoomToPrestige(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xa3170
