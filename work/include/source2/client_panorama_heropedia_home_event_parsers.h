#pragma once
// src: str ("DACShowCreditsPage" @ 0xd0a728, "DACShowHeropediaPage" @ 0xd0a8d0, "DACShowHeropediaUnderlordsPage" @ 0xd0a908, "DACShowHeropediaHeroesPage" @ 0xd0a8e8, "DACShowHeropediaSynergiesPage" @ 0xd0a928, "DACShowHeropediaItemsPage" @ 0xd0a948, ... (21 events))
//      client.dll:0xb36a0..0xc7a90 (21 x 172 B)
// Canonical Panorama UI Heropedia, Play, and Home dashboard zero-argument event string parsers
// (reads panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACShowCreditsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb35a0
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb4490
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaUnderlordsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb4640
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaHeroesPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb47f0
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaSynergiesPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb49a0
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaItemsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb4b50
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaCreepsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb4d00
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaSeasonPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb4eb0
extern panorama::IUIEvent* CreateUIEvent_DACShowHeropediaHowToPlay(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb5060
extern panorama::IUIEvent* CreateUIEvent_DACHeropediaShowHeroesByTierPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb5240
extern panorama::IUIEvent* CreateUIEvent_DACHeropediaShowHeroesByNamePage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb53f0
extern panorama::IUIEvent* CreateUIEvent_DACHeropediaShowItemsByTierPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb55b0
extern panorama::IUIEvent* CreateUIEvent_DACHeropediaShowItemsByTypePage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb5760
extern panorama::IUIEvent* CreateUIEvent_DACHeropediaShowItemsByNamePage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xb5910
extern panorama::IUIEvent* CreateUIEvent_DACMatchAbandoned(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc5250
extern panorama::IUIEvent* CreateUIEvent_DACShowPlayPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc5400
extern panorama::IUIEvent* CreateUIEvent_DACPlayLaunchLastPlayedMode(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc5700
extern panorama::IUIEvent* CreateUIEvent_DACPlayUpdateLayout(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc58b0
extern panorama::IUIEvent* CreateUIEvent_DACShowUnderlordsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc6ce0
extern panorama::IUIEvent* CreateUIEvent_DACShowHomePage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc77e0
extern panorama::IUIEvent* CreateUIEvent_DACToggleSocialPanel(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc7990

panorama::IUIEvent* ParseUIEvent_DACShowCreditsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb36a0
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb4590
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaUnderlordsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb4740
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaHeroesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb48f0
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaSynergiesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb4aa0
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaItemsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb4c50
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaCreepsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb4e00
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaSeasonPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb4fb0
panorama::IUIEvent* ParseUIEvent_DACShowHeropediaHowToPlay(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb5160
panorama::IUIEvent* ParseUIEvent_DACHeropediaShowHeroesByTierPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb5340
panorama::IUIEvent* ParseUIEvent_DACHeropediaShowHeroesByNamePage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb54f0
panorama::IUIEvent* ParseUIEvent_DACHeropediaShowItemsByTierPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb56b0
panorama::IUIEvent* ParseUIEvent_DACHeropediaShowItemsByTypePage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb5860
panorama::IUIEvent* ParseUIEvent_DACHeropediaShowItemsByNamePage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xb5a10
panorama::IUIEvent* ParseUIEvent_DACMatchAbandoned(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc5350
panorama::IUIEvent* ParseUIEvent_DACShowPlayPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc5500
panorama::IUIEvent* ParseUIEvent_DACPlayLaunchLastPlayedMode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc5800
panorama::IUIEvent* ParseUIEvent_DACPlayUpdateLayout(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc59b0
panorama::IUIEvent* ParseUIEvent_DACShowUnderlordsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc6de0
panorama::IUIEvent* ParseUIEvent_DACShowHomePage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc78e0
panorama::IUIEvent* ParseUIEvent_DACToggleSocialPanel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0xc7a90
