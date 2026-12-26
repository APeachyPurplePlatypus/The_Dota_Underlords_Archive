// src: str ("DACLeaderboardEntryMuteClicked" @ 0xd30070, "DACReconnectLobby" @ 0xd30448, "DACShowCityCrawlChallenges" @ 0xd30500, "DACMatchMakingForceMatch" @ 0xd30598, "ExternalBrowserGoToFeedback" @ 0xd30790, "DACShowSeason1Intro" @ 0xd30888, ... (37 events))
//      client.dll:0x175e40..0x1afff0 (37 x 172 B)
// Reconstructed Panorama UI Leaderboard, Reconnect, Match Intro/Outro, Party, and BattlePass Progress zero-argument event string parsers.

#include "../../include/source2/client_panorama_party_match_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACLeaderboardEntryMuteClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACLeaderboardEntryMuteClicked(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACReconnectLobby(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACReconnectLobby(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowCityCrawlChallenges(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowCityCrawlChallenges(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMatchMakingForceMatch(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMatchMakingForceMatch(pClient);
}

panorama::IUIEvent* ParseUIEvent_ExternalBrowserGoToFeedback(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_ExternalBrowserGoToFeedback(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowSeason1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowSeason1Intro(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACOnSeason1IntroClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACOnSeason1IntroClosed(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACShowEndingScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACShowEndingScreen(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMatchIntroFadeOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMatchIntroFadeOut(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPlayersDoneAnimating(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPlayersDoneAnimating(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMatchIntroFinish(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMatchIntroFinish(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACMatchOutroFinish(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACMatchOutroFinish(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACProfileBuyEXP(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACProfileBuyEXP(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACToggleMuteStatus(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACToggleMuteStatus(pClient);
}

panorama::IUIEvent* ParseUIEvent_AsyncUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_AsyncUpdate(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupFriendCodeClear(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupFriendCodeClear(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyInviteUsers(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyInviteUsers(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyOpenParty(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyOpenParty(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyCloseParty(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyCloseParty(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCopyPartyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCopyPartyCode(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupInvitationAcceptedDone(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupInvitationAcceptedDone(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCreatePartyPreMatchDetails(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCreatePartyPreMatchDetails(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACCreateParty(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACCreateParty(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACJoinPartyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACJoinPartyCode(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupJoinPartyCode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupJoinPartyCode(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupSetTeamName(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupSetTeamName(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPopupClearTeamName(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPopupClearTeamName(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyCancelMM(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyCancelMM(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyRefresh(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyRefresh(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyInviteAccept(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyInviteAccept(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyInviteReject(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyInviteReject(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyMemberToggleType(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyMemberToggleType(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyMemberToggleReady(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyMemberToggleReady(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACPartyMemberReportInvalidVersion(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACPartyMemberReportInvalidVersion(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBattlepassProgressNextEvent(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBattlepassProgressNextEvent(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACBattlepassProgressComplete(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACBattlepassProgressComplete(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACUserCompletedPurchase(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACUserCompletedPurchase(pClient);
}
