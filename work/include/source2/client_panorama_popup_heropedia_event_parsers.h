#pragma once
// src: str ("DACDebugEventResetEverything" @ 0xd393f0, "DACDebugUnlockBattlepass" @ 0xd39410, "DACDebugEventUnlockUnderlordItems" @ 0xd394b0, "DACDebugGrantCredits" @ 0xd394d8, "DACToggleDebugPurchaseButtons" @ 0xd394f0, "DACOnPurchaseConfirm" @ 0xd39430, ... (37 events))
//      client.dll:0x1b01d0..0x1bfd30 (37 x 172 B)
// Canonical Panorama UI Purchase Debug, FriendCode Popup, Intro Popups, Hero Popup, and Heropedia Popup zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACDebugEventResetEverything(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b00d0
extern panorama::IUIEvent* CreateUIEvent_DACDebugUnlockBattlepass(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b0280
extern panorama::IUIEvent* CreateUIEvent_DACDebugEventUnlockUnderlordItems(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b0610
extern panorama::IUIEvent* CreateUIEvent_DACDebugGrantCredits(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b07c0
extern panorama::IUIEvent* CreateUIEvent_DACToggleDebugPurchaseButtons(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b0970
extern panorama::IUIEvent* CreateUIEvent_DACOnPurchaseConfirm(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b0b20
extern panorama::IUIEvent* CreateUIEvent_DACShowLootItemOdds(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b0eb0
extern panorama::IUIEvent* CreateUIEvent_DACPopupCityCrawlDoPrestige(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b3340
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodeAddFriend(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b3c50
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodeGenerate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b3e00
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodeRevoke(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b3fb0
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodeReconnect(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b4160
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodeReconnectCopyCode(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b4310
extern panorama::IUIEvent* CreateUIEvent_DACPopupFriendCodePopupConfirm(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b8850
extern panorama::IUIEvent* CreateUIEvent_DACShowSeason0IntroPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b95d0
extern panorama::IUIEvent* CreateUIEvent_DACShowJullIntroPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b9780
extern panorama::IUIEvent* CreateUIEvent_DACShowTutorialIntroPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b9930
extern panorama::IUIEvent* CreateUIEvent_DACShowGameModePickerPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b9ae0
extern panorama::IUIEvent* CreateUIEvent_DACShowPuzzleVictoryPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1b9c90
extern panorama::IUIEvent* CreateUIEvent_DACShowWeeklyChallengePopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x168eb0
extern panorama::IUIEvent* CreateUIEvent_DACTutorialStartBotGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ba0d0
extern panorama::IUIEvent* CreateUIEvent_DACTutorialBackToDashboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1ba280
extern panorama::IUIEvent* CreateUIEvent_HeroPopupSetPrevious(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bab50
extern panorama::IUIEvent* CreateUIEvent_HeroPopupSetNext(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bad00
extern panorama::IUIEvent* CreateUIEvent_HeroPopupShowAbility(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1baeb0
extern panorama::IUIEvent* CreateUIEvent_HeroPopupShowStats(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bb060
extern panorama::IUIEvent* CreateUIEvent_OnHeropediaButtonResetPressed(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bde60
extern panorama::IUIEvent* CreateUIEvent_OnHeropediaToggleOwnedHeroes(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1be010
extern panorama::IUIEvent* CreateUIEvent_OnHeropediaToggleOwnedItems(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1be1c0
extern panorama::IUIEvent* CreateUIEvent_HeropediaPopupShowHowToPlayPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1be370
extern panorama::IUIEvent* CreateUIEvent_HeropediaPopupShowHeroesPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1be520
extern panorama::IUIEvent* CreateUIEvent_HeropediaPopupShowItemsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1be6d0
extern panorama::IUIEvent* CreateUIEvent_HeropediaPopupShowSynergiesPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1be880
extern panorama::IUIEvent* CreateUIEvent_HeropediaPopupShowCreepsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bea30
extern panorama::IUIEvent* CreateUIEvent_HeropediaPopupShowSeasonPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bebe0
extern panorama::IUIEvent* CreateUIEvent_HeropediaSynergyPopupSetPrevious(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bfa80
extern panorama::IUIEvent* CreateUIEvent_HeropediaSynergyPopupSetNext(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1bfc30

panorama::IUIEvent* ParseUIEvent_DACDebugEventResetEverything(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b01d0
panorama::IUIEvent* ParseUIEvent_DACDebugUnlockBattlepass(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b0380
panorama::IUIEvent* ParseUIEvent_DACDebugEventUnlockUnderlordItems(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b0710
panorama::IUIEvent* ParseUIEvent_DACDebugGrantCredits(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b08c0
panorama::IUIEvent* ParseUIEvent_DACToggleDebugPurchaseButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b0a70
panorama::IUIEvent* ParseUIEvent_DACOnPurchaseConfirm(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b0c20
panorama::IUIEvent* ParseUIEvent_DACShowLootItemOdds(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b0fb0
panorama::IUIEvent* ParseUIEvent_DACPopupCityCrawlDoPrestige(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b3440
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeAddFriend(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b3d50
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeGenerate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b3f00
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeRevoke(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b40b0
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeReconnect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b4260
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeReconnectCopyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b4410
panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodePopupConfirm(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b8950
panorama::IUIEvent* ParseUIEvent_DACShowSeason0IntroPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b96d0
panorama::IUIEvent* ParseUIEvent_DACShowJullIntroPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b9880
panorama::IUIEvent* ParseUIEvent_DACShowTutorialIntroPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b9a30
panorama::IUIEvent* ParseUIEvent_DACShowGameModePickerPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b9be0
panorama::IUIEvent* ParseUIEvent_DACShowPuzzleVictoryPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b9d90
panorama::IUIEvent* ParseUIEvent_DACShowWeeklyChallengePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1b9e40
panorama::IUIEvent* ParseUIEvent_DACTutorialStartBotGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ba1d0
panorama::IUIEvent* ParseUIEvent_DACTutorialBackToDashboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1ba380
panorama::IUIEvent* ParseUIEvent_HeroPopupSetPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bac50
panorama::IUIEvent* ParseUIEvent_HeroPopupSetNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bae00
panorama::IUIEvent* ParseUIEvent_HeroPopupShowAbility(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bafb0
panorama::IUIEvent* ParseUIEvent_HeroPopupShowStats(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bb160
panorama::IUIEvent* ParseUIEvent_OnHeropediaButtonResetPressed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bdf60
panorama::IUIEvent* ParseUIEvent_OnHeropediaToggleOwnedHeroes(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1be110
panorama::IUIEvent* ParseUIEvent_OnHeropediaToggleOwnedItems(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1be2c0
panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowHowToPlayPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1be470
panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowHeroesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1be620
panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowItemsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1be7d0
panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowSynergiesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1be980
panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowCreepsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1beb30
panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowSeasonPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bece0
panorama::IUIEvent* ParseUIEvent_HeropediaSynergyPopupSetPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bfb80
panorama::IUIEvent* ParseUIEvent_HeropediaSynergyPopupSetNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1bfd30
