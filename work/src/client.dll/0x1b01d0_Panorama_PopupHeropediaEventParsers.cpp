// src: str ("DACDebugEventResetEverything" @ 0xd393f0, "DACDebugUnlockBattlepass" @ 0xd39410, "DACDebugEventUnlockUnderlordItems" @ 0xd394b0, "DACDebugGrantCredits" @ 0xd394d8, "DACToggleDebugPurchaseButtons" @ 0xd394f0, "DACOnPurchaseConfirm" @ 0xd39430, ... (37 events))
//      client.dll:0x1b01d0..0x1bfd30 (37 x 172 B)
// Reconstructed Panorama UI Purchase Debug, FriendCode Popup, Intro Popups, Hero Popup, and Heropedia Popup zero-argument event string parsers.

#include "../../include/source2/client_panorama_popup_heropedia_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACDebugEventResetEverything(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACDebugEventResetEverything(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACDebugUnlockBattlepass(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACDebugUnlockBattlepass(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACDebugEventUnlockUnderlordItems(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACDebugEventUnlockUnderlordItems(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACDebugGrantCredits(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACDebugGrantCredits(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACToggleDebugPurchaseButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACToggleDebugPurchaseButtons(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACOnPurchaseConfirm(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACOnPurchaseConfirm(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowLootItemOdds(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowLootItemOdds(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupCityCrawlDoPrestige(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupCityCrawlDoPrestige(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeAddFriend(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodeAddFriend(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeGenerate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodeGenerate(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeRevoke(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodeRevoke(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeReconnect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodeReconnect(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeReconnectCopyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodeReconnectCopyCode(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodePopupConfirm(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodePopupConfirm(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowSeason0IntroPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowSeason0IntroPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowJullIntroPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowJullIntroPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowTutorialIntroPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowTutorialIntroPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowGameModePickerPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowGameModePickerPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowPuzzleVictoryPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowPuzzleVictoryPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowWeeklyChallengePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowWeeklyChallengePopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACTutorialStartBotGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACTutorialStartBotGame(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACTutorialBackToDashboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACTutorialBackToDashboard(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeroPopupSetPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeroPopupSetPrevious(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeroPopupSetNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeroPopupSetNext(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeroPopupShowAbility(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeroPopupShowAbility(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeroPopupShowStats(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeroPopupShowStats(pClient);
}

panorama::IUIEvent* ParseUIEvent_OnHeropediaButtonResetPressed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_OnHeropediaButtonResetPressed(pClient);
}

panorama::IUIEvent* ParseUIEvent_OnHeropediaToggleOwnedHeroes(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_OnHeropediaToggleOwnedHeroes(pClient);
}

panorama::IUIEvent* ParseUIEvent_OnHeropediaToggleOwnedItems(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_OnHeropediaToggleOwnedItems(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowHowToPlayPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaPopupShowHowToPlayPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowHeroesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaPopupShowHeroesPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowItemsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaPopupShowItemsPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowSynergiesPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaPopupShowSynergiesPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowCreepsPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaPopupShowCreepsPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaPopupShowSeasonPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaPopupShowSeasonPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaSynergyPopupSetPrevious(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaSynergyPopupSetPrevious(pClient);
}

panorama::IUIEvent* ParseUIEvent_HeropediaSynergyPopupSetNext(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_HeropediaSynergyPopupSetNext(pClient);
}
