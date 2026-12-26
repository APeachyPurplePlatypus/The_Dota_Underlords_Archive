// src: str ("DACCarouselChanged" @ 0xd103a8, "DACBattlePassScrollNext" @ 0xd106e0, "DACBattlePassScrollPrevious" @ 0xd106f8, "DACBattlePassScrollCurrent" @ 0xd10718, "DACShowBattlePassS1Intro" @ 0xd10648, "DACBattlepassRewardXpAnimationComplete" @ 0xd107f0, ... (16 events))
//      client.dll:0x92050..0x9f7f0 (16 x 172 B)
// Reconstructed Panorama UI BattlePass, Intro, and Achievements zero-argument event string parsers.

#include "../../include/source2/client_panorama_battlepass_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACCarouselChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCarouselChanged(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBattlePassScrollNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBattlePassScrollNext(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBattlePassScrollPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBattlePassScrollPrevious(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBattlePassScrollCurrent(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBattlePassScrollCurrent(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowBattlePassS1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowBattlePassS1Intro(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBattlepassRewardXpAnimationComplete(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBattlepassRewardXpAnimationComplete(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACOpenRewardsAbout(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACOpenRewardsAbout(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACOnCloseBattlePassS1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACOnCloseBattlePassS1Intro(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBlockInput(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBlockInput(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACIntroAnimationStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACIntroAnimationStart(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACIntroAnimationFadeOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACIntroAnimationFadeOut(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACIntroAnimationComplete(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACIntroAnimationComplete(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowAchievementsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowAchievementsPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACClaimAchievement(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACClaimAchievement(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACRewardRedeemedSuccess(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACRewardRedeemedSuccess(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACAchievementClaimFailed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACAchievementClaimFailed(pClient);
}
