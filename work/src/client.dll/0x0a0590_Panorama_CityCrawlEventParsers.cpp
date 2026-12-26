// src: str ("DACChallengePopupClosed" @ 0xd092b8, "DACShowChallengeWorldMapPage" @ 0xd09380, "DACChallengeWorldMapHideClaimPopup" @ 0xd09000, "DACChallengeWorldMapHideChallengePopup" @ 0xd09050, "DACChallengeWorldMapToggleClaimMode" @ 0xd09078, "DACChallengeWorldMapDevBuildings" @ 0xd090a0, ... (20 events))
//      client.dll:0xa0590..0xa3170 (20 x 172 B)
// Reconstructed Panorama UI CityCrawl and Challenge World Map zero-argument event string parsers.

#include "../../include/source2/client_panorama_citycrawl_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACChallengePopupClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengePopupClosed(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowChallengeWorldMapPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowChallengeWorldMapPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapHideClaimPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapHideClaimPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapHideChallengePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapHideChallengePopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapToggleClaimMode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapToggleClaimMode(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevBuildings(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapDevBuildings(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevGetAKey(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapDevGetAKey(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevZoneRewardPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapDevZoneRewardPopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapDevPrestigePopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapDevPrestigePopup(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeMapToggleLegend(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeMapToggleLegend(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapReset(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapReset(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeWorldMapHideChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeWorldMapHideChallenge(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACToggleStreetFightInventory(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACToggleStreetFightInventory(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCityCrawlMapUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCityCrawlMapUpdate(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowCityCrawlIntro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowCityCrawlIntro(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeMapVideoOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeMapVideoOver(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACChallengeMapZoomToIntroNodes(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACChallengeMapZoomToIntroNodes(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACGoToBattlePassPurchase(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACGoToBattlePassPurchase(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCityCrawlCompleteEverything(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCityCrawlCompleteEverything(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACZoomToPrestige(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACZoomToPrestige(pClient);
}
