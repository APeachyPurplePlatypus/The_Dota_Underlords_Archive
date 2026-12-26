// src: str ("DACCloseFriendsButtonClicked" @ 0xd2b120, "DACManageFriendsClicked" @ 0xd2b1a8, "DACFriendCategoryClicked" @ 0xd2b188, "DACFriendCodeClicked" @ 0xd2b170, "DACFriendsPanelButtonClicked" @ 0xd2b150, "DACSwitchToGame" @ 0xd30550, ... (29 events))
//      client.dll:0x1426c0..0x148800 (29 x 172 B)
// Reconstructed Panorama UI Friends, Layout, Matchmaking, Party, Steam Session, SaveGame, and Navigation zero-argument event string parsers.

#include "../../include/source2/client_panorama_friends_session_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACCloseFriendsButtonClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCloseFriendsButtonClicked(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACManageFriendsClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACManageFriendsClicked(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACFriendCategoryClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACFriendCategoryClicked(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACFriendCodeClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACFriendCodeClicked(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACFriendsPanelButtonClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACFriendsPanelButtonClicked(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSwitchToGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSwitchToGame(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSwitchToDashboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSwitchToDashboard(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACResolutionChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACResolutionChanged(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACForceMobileLayoutChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACForceMobileLayoutChanged(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACForceTouchInputChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACForceTouchInputChanged(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACScreenLayoutSizeChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACScreenLayoutSizeChanged(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCancelMatchmaking(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCancelMatchmaking(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartySelectTeam(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartySelectTeam(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyLeave(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyLeave(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMainUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMainUpdate(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLogin(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLogin(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamReconnect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamReconnect(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACSteamLogout(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACSteamLogout(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACToggleInvisibleMode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACToggleInvisibleMode(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACGameDeactivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACGameDeactivate(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACRestartNewGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACRestartNewGame(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACResumeSaveGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACResumeSaveGame(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACDeleteSaveGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACDeleteSaveGame(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMaybeShowSeason1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMaybeShowSeason1Intro(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMapPropEditorPropAssigned(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMapPropEditorPropAssigned(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACRewardPopupClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACRewardPopupClosed(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACNavigateBack(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACNavigateBack(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACNavigateForward(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACNavigateForward(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACLeaveLobby(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACLeaveLobby(pClient);
}
