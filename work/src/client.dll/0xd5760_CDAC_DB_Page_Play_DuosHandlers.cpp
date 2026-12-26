// src: RTTI .?AVCDAC_DB_Page_Play@@ (constructor client.dll:0x0d24b0 registers these handlers); str "DuosMatchType",
//      "DuosMatchmakingType", "DuosTeammateType", "StandardClassicToggle". The turbo / standard / training handlers are in
//      0x0d55c0_CDAC_DB_Page_Play_MatchTypeHandlers.cpp.
#include "source2/client_panorama_play_recommended_handlers.h"
#include "source2/tier1/convar.h"

// src: str "dac_recent_*" ConVars registered by the dynamic initializers client.dll:0x8060..0x81a0
extern ConVar dac_recent_standard_classic;      // src: client.dll:0x1146820
extern ConVar dac_recent_duos_match_type;       // src: client.dll:0x11468b0
extern ConVar dac_recent_duos_matchmaking_type; // src: client.dll:0x1146940
extern ConVar dac_recent_duos_teammate;         // src: client.dll:0x1146af0

extern CDACParty* g_pDACParty; // src: client.dll:0x11574b8; guess: name (the party the local player is in)

// client.dll:0x0d5760
bool CDAC_DB_Page_Play::OnPlayDuosSetMatchType(int nMatchType) {
    switch (nMatchType) {
    case 0:
        m_pPanel->SwitchClass("DuosMatchType", "DuosMatchTypeMultiplayer");
        break;
    case 3:
        m_pPanel->SwitchClass("DuosMatchType", "DuosMatchTypeBots");
        break;
    }
    dac_recent_duos_match_type.SetValue(nMatchType);
    RefreshDuosTeammate(g_pDACParty);
    FUN_000d3750();
    return true;
}

// client.dll:0x0d57d0
bool CDAC_DB_Page_Play::OnPlayDuosSetMatchmakingType(int nMatchmakingType) {
    switch (nMatchmakingType) {
    case 1:
        m_pPanel->SwitchClass("DuosMatchmakingType", "DuosMatchmakingTypeCasual");
        break;
    case 4:
        m_pPanel->SwitchClass("DuosMatchmakingType", "DuosMatchmakingTypeRanked");
        break;
    }
    dac_recent_duos_matchmaking_type.SetValue(nMatchmakingType);
    RefreshDuosTeammate(g_pDACParty);
    FUN_000d3750();
    return true;
}

// client.dll:0x0d5880
bool CDAC_DB_Page_Play::OnPlayDuosSetTeammateType(int nTeammateType) {
    switch (nTeammateType) {
    case 0:
        m_pPanel->SwitchClass("DuosTeammateType", "DuosTeammateTypeInvite");
        SetDialogVariableLocString("duos_teammate", "#DAC_MatchTypeInviteAFriend");
        break;
    case 1:
        m_pPanel->SwitchClass("DuosTeammateType", "DuosTeammateTypeBot");
        SetDialogVariableLocString("duos_teammate", "#DAC_MatchTypeBotTeammate");
        break;
    }
    dac_recent_duos_teammate.SetValue(nTeammateType);
    m_pPanel->SwitchClass("SelectedMode", "SelectedModeDuos");
    RefreshDuosTeammate(g_pDACParty);
    return true;
}

// client.dll:0x0d5940
bool CDAC_DB_Page_Play::OnPlayDuosToggleTeammateType() {
    int nTeammateType;
    if (FindChildInLayoutFile("DuosTeammateToggle")->m_pPanel->IsSelected()) {
        m_pPanel->SwitchClass("DuosTeammateType", "DuosTeammateTypeBot");
        SetDialogVariableLocString("duos_teammate", "#DAC_MatchTypeBotTeammate");
        nTeammateType = 1;
    } else {
        m_pPanel->SwitchClass("DuosTeammateType", "DuosTeammateTypeInvite");
        SetDialogVariableLocString("duos_teammate", "#DAC_MatchTypeInviteAFriend");
        nTeammateType = 0;
    }
    dac_recent_duos_teammate.SetValue(nTeammateType);
    RefreshDuosTeammate(g_pDACParty);
    return true;
}

// client.dll:0x0d5a00
bool CDAC_DB_Page_Play::OnPlayStandardToggleClassic() {
    dac_recent_standard_classic.SetValue(FindChildInLayoutFile("StandardClassicToggle")->m_pPanel->IsSelected() ? 1 : 0);
    FUN_000d3750();
    return true;
}
