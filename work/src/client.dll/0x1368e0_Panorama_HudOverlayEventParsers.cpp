// src: str ("DACIntroStarted" @ 0xd2be48, "DACIntroFinished" @ 0xd2be30, "DACPuzzleIntroStarted" @ 0xd2be18, "DACPuzzleIntroFinished" @ 0xd2be00, "DACShowHudZoo" @ 0xd2be98, "DACHideHudZoo" @ 0xd2be88, ... (10 events))
//      client.dll:0x1368e0..0x1378f0 (10 x 172 B)
// Reconstructed Panorama UI HUD Intro, PuzzleIntro, Zoo Overlay, and MenuButtons zero-argument event string parsers.

#include "../../include/source2/client_panorama_hud_overlay_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACIntroStarted(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACIntroStarted(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACIntroFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACIntroFinished(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPuzzleIntroStarted(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPuzzleIntroStarted(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPuzzleIntroFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPuzzleIntroFinished(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowHudZoo(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowHudZoo(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACHideHudZoo(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACHideHudZoo(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACHudUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACHudUpdate(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowMenuButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowMenuButtons(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACToggleMenuButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACToggleMenuButtons(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACHideMenuButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACHideMenuButtons(pClient);
}
