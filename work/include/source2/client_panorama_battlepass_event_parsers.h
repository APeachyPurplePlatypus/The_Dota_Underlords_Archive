#pragma once
// src: str ("DACCarouselChanged" @ 0xd103a8, "DACBattlePassScrollNext" @ 0xd106e0, "DACBattlePassScrollPrevious" @ 0xd106f8, "DACBattlePassScrollCurrent" @ 0xd10718, "DACShowBattlePassS1Intro" @ 0xd10648, "DACBattlepassRewardXpAnimationComplete" @ 0xd107f0, ... (16 events))
//      client.dll:0x92050..0x9f7f0 (16 x 172 B)
// Canonical Panorama UI BattlePass, Intro, and Achievements zero-argument event string parsers
// (reads panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACCarouselChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x91f50
extern panorama::IUIEvent* CreateUIEvent_DACBattlePassScrollNext(panorama::IUIPanelClient* pPanel); // src: client.dll:0x931f0
extern panorama::IUIEvent* CreateUIEvent_DACBattlePassScrollPrevious(panorama::IUIPanelClient* pPanel); // src: client.dll:0x933a0
extern panorama::IUIEvent* CreateUIEvent_DACBattlePassScrollCurrent(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93550
extern panorama::IUIEvent* CreateUIEvent_DACShowBattlePassS1Intro(panorama::IUIPanelClient* pPanel); // src: client.dll:0x938a0
extern panorama::IUIEvent* CreateUIEvent_DACBattlepassRewardXpAnimationComplete(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93a50
extern panorama::IUIEvent* CreateUIEvent_DACOpenRewardsAbout(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93ca0
extern panorama::IUIEvent* CreateUIEvent_DACOnCloseBattlePassS1Intro(panorama::IUIPanelClient* pPanel); // src: client.dll:0x95780
extern panorama::IUIEvent* CreateUIEvent_DACBlockInput(panorama::IUIPanelClient* pPanel); // src: client.dll:0x95cf0
extern panorama::IUIEvent* CreateUIEvent_DACIntroAnimationStart(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9de50
extern panorama::IUIEvent* CreateUIEvent_DACIntroAnimationFadeOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9e000
extern panorama::IUIEvent* CreateUIEvent_DACIntroAnimationComplete(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9e1b0
extern panorama::IUIEvent* CreateUIEvent_DACShowAchievementsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9ee60
extern panorama::IUIEvent* CreateUIEvent_DACClaimAchievement(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9f320
extern panorama::IUIEvent* CreateUIEvent_DACRewardRedeemedSuccess(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9f4d0
extern panorama::IUIEvent* CreateUIEvent_DACAchievementClaimFailed(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9f6f0

panorama::IUIEvent* ParseUIEvent_DACCarouselChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x92050
panorama::IUIEvent* ParseUIEvent_DACBattlePassScrollNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x932f0
panorama::IUIEvent* ParseUIEvent_DACBattlePassScrollPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x934a0
panorama::IUIEvent* ParseUIEvent_DACBattlePassScrollCurrent(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93650
panorama::IUIEvent* ParseUIEvent_DACShowBattlePassS1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x939a0
panorama::IUIEvent* ParseUIEvent_DACBattlepassRewardXpAnimationComplete(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93b50
panorama::IUIEvent* ParseUIEvent_DACOpenRewardsAbout(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93da0
panorama::IUIEvent* ParseUIEvent_DACOnCloseBattlePassS1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x95880
panorama::IUIEvent* ParseUIEvent_DACBlockInput(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x95df0
panorama::IUIEvent* ParseUIEvent_DACIntroAnimationStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9df50
panorama::IUIEvent* ParseUIEvent_DACIntroAnimationFadeOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9e100
panorama::IUIEvent* ParseUIEvent_DACIntroAnimationComplete(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9e2b0
panorama::IUIEvent* ParseUIEvent_DACShowAchievementsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9ef60
panorama::IUIEvent* ParseUIEvent_DACClaimAchievement(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9f420
panorama::IUIEvent* ParseUIEvent_DACRewardRedeemedSuccess(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9f5d0
panorama::IUIEvent* ParseUIEvent_DACAchievementClaimFailed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9f7f0
