// src: str ("ItemPopupSetPrevious" @ 0xd3e1c0, "ItemPopupSetNext" @ 0xd3e160, "DACPopupPatchIntroLaunchURL" @ 0xd3e3d0, "DACCancelLookingForMatch" @ 0xd3e478, "DACSelectAsActiveChallenge" @ 0xd3e900, "DACLaunchSelectedChallengePuzzle" @ 0xd3e8d8, ... (27 events))
//      client.dll:0x1c1180..0x1d03e0 (27 x 172 B)
// Reconstructed Panorama UI Item Popup, CityCrawl Challenges, PostGame/Reward Popups, and Steam Login zero-argument event string parsers.

#include "../../include/source2/client_panorama_challenge_steam_login_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_ItemPopupSetPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_ItemPopupSetPrevious(pClient);
}

panorama::IUIEvent* ParseUIEvent_ItemPopupSetNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_ItemPopupSetNext(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupPatchIntroLaunchURL(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupPatchIntroLaunchURL(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCancelLookingForMatch(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCancelLookingForMatch(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSelectAsActiveChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSelectAsActiveChallenge(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACLaunchSelectedChallengePuzzle(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACLaunchSelectedChallengePuzzle(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACLaunchIntroChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACLaunchIntroChallenge(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACConfirmCityKey(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACConfirmCityKey(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACUseCityKey(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACUseCityKey(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACClaimChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACClaimChallenge(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACLaunchSelectedChallengeStreetFight(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACLaunchSelectedChallengeStreetFight(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPostGamePopupClaim(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPostGamePopupClaim(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPuzzleVictoryReturnToCrawl(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPuzzleVictoryReturnToCrawl(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPuzzleVictoryReturnToDashboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPuzzleVictoryReturnToDashboard(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACRankPopupChangeRank(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACRankPopupChangeRank(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupRewardContinueOrClose(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupRewardContinueOrClose(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupRewardEquip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupRewardEquip(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupRewardSkipAll(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupRewardSkipAll(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupSeason1IntroPlayTrailer(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupSeason1IntroPlayTrailer(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLoginResultSteamGuard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLoginResultSteamGuard(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLoginStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLoginStart(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLoginHelp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLoginHelp(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLoginCreateAccount(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLoginCreateAccount(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLoginSubmitUsernamePassword(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLoginSubmitUsernamePassword(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLoginSubmitSteamGuard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLoginSubmitSteamGuard(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCancelSteamLogin(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCancelSteamLogin(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowSteamPasswordClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowSteamPasswordClicked(pClient);
}
