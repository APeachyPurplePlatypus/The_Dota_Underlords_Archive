#pragma once
// src: str ("DACHidePlayerTooltip" @ 0xd4d260, "DACShowXPTooltip" @ 0xd4d228, "DACHideXPTooltip" @ 0xd4d1e0, "DACHideHeroTooltip" @ 0xd4d328, "DACToggleHintsContainer" @ 0xd4bbe8, "DACShowShopAbilityTooltip" @ 0xd4bbc8, ... (19 events))
//      client.dll:0x210600..0x21e200 (19 x 172 B)
// Canonical Panorama UI Player/XP/Hero/Shop Tooltip, Swipe Gestures, and Talent Browser/Selector zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACHidePlayerTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x210500
extern panorama::IUIEvent* CreateUIEvent_DACShowXPTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2106b0
extern panorama::IUIEvent* CreateUIEvent_DACHideXPTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x210860
extern panorama::IUIEvent* CreateUIEvent_DACHideHeroTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13c0c0
extern panorama::IUIEvent* CreateUIEvent_DACToggleHintsContainer(panorama::IUIPanelClient* pPanel); // src: client.dll:0x211240
extern panorama::IUIEvent* CreateUIEvent_DACShowShopAbilityTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2113f0
extern panorama::IUIEvent* CreateUIEvent_DACShowHeroOddsPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2115a0
extern panorama::IUIEvent* CreateUIEvent_DACShopShowXPTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2117a0
extern panorama::IUIEvent* CreateUIEvent_DACShopHideXPTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x211950
extern panorama::IUIEvent* CreateUIEvent_SwipeUp(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2199a0
extern panorama::IUIEvent* CreateUIEvent_SwipeDown(panorama::IUIPanelClient* pPanel); // src: client.dll:0x219b50
extern panorama::IUIEvent* CreateUIEvent_SwipeLeft(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe1c60
extern panorama::IUIEvent* CreateUIEvent_SwipeRight(panorama::IUIPanelClient* pPanel); // src: client.dll:0xe1d60
extern panorama::IUIEvent* CreateUIEvent_SwipedTo(panorama::IUIPanelClient* pPanel); // src: client.dll:0x219e60
extern panorama::IUIEvent* CreateUIEvent_SwipedToPanel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x21a010
extern panorama::IUIEvent* CreateUIEvent_DACTalentBrowserClick(panorama::IUIPanelClient* pPanel); // src: client.dll:0x21c3e0
extern panorama::IUIEvent* CreateUIEvent_DACTalentBrowserEatClick(panorama::IUIPanelClient* pPanel); // src: client.dll:0x21c770
extern panorama::IUIEvent* CreateUIEvent_DACTalentSelectorClick(panorama::IUIPanelClient* pPanel); // src: client.dll:0x21df50
extern panorama::IUIEvent* CreateUIEvent_DACTalentSelectorUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x21e100

panorama::IUIEvent* ParseUIEvent_DACHidePlayerTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x210600
panorama::IUIEvent* ParseUIEvent_DACShowXPTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2107b0
panorama::IUIEvent* ParseUIEvent_DACHideXPTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x210960
panorama::IUIEvent* ParseUIEvent_DACHideHeroTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x210af0
panorama::IUIEvent* ParseUIEvent_DACToggleHintsContainer(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x211340
panorama::IUIEvent* ParseUIEvent_DACShowShopAbilityTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2114f0
panorama::IUIEvent* ParseUIEvent_DACShowHeroOddsPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2116a0
panorama::IUIEvent* ParseUIEvent_DACShopShowXPTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2118a0
panorama::IUIEvent* ParseUIEvent_DACShopHideXPTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x211a50
panorama::IUIEvent* ParseUIEvent_SwipeUp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x219aa0
panorama::IUIEvent* ParseUIEvent_SwipeDown(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x219c50
panorama::IUIEvent* ParseUIEvent_SwipeLeft(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x219d00
panorama::IUIEvent* ParseUIEvent_SwipeRight(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x219db0
panorama::IUIEvent* ParseUIEvent_SwipedTo(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x219f60
panorama::IUIEvent* ParseUIEvent_SwipedToPanel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x21a110
panorama::IUIEvent* ParseUIEvent_DACTalentBrowserClick(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x21c4e0
panorama::IUIEvent* ParseUIEvent_DACTalentBrowserEatClick(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x21c870
panorama::IUIEvent* ParseUIEvent_DACTalentSelectorClick(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x21e050
panorama::IUIEvent* ParseUIEvent_DACTalentSelectorUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x21e200
