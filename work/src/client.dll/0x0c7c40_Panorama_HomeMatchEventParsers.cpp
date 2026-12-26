// src: str ("DACShowSocialPanel" @ 0xd16de8, "DACHomeIOSMute" @ 0xd16ea0, "DACMatchTypeSelect" @ 0xd16e40, "DACEditBoardProps" @ 0xd17348, "DACShowLoadoutPage" @ 0xd172d0, "DACQuitApp" @ 0xd16e18, ... (9 events))
//      client.dll:0xc7c40..0xc8f60 (9 x 172 B)
// Reconstructed Panorama UI Home, Social, Match, and Quit zero-argument event string parsers.

#include "../../include/source2/client_panorama_home_match_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACShowSocialPanel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowSocialPanel(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACHomeIOSMute(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACHomeIOSMute(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMatchTypeSelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMatchTypeSelect(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACEditBoardProps(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACEditBoardProps(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowLoadoutPage(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowLoadoutPage(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACQuitApp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACQuitApp(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACQuitAppConfirmed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACQuitAppConfirmed(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBotDifficultySelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBotDifficultySelect(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowTalentInfoPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowTalentInfoPopup(pClient);
}
