// src: RTTI CDAC_UI_MiniProfile, client.dll:0x1873b0, slot 26
#include "include/dac_event_progression.h"
#include "source2/client_dac_ui_player_avatar.h"
#include "source2/client_ui_panel_layouts.h"
#include <string.h>

extern "C" __declspec(dllimport) int V_atoi(const char*);

using panorama::CPanoramaSymbol;

bool CDAC_UI_MiniProfile::BSetProperty(CPanoramaSymbol name, const char* value) {
    static CPanoramaSymbol dashboardMode("dashboardmode");
    static CPanoramaSymbol accountID("accountid");
    static CPanoramaSymbol showParticles("showparticles");
    static CPanoramaSymbol showName("showname");
    static CPanoramaSymbol showRank("showrank");
    static CPanoramaSymbol allowActions("allowactions");
    static CPanoramaSymbol selectedPlayer("selectedplayer");

    if (name == dashboardMode) {
        AddClass("DashboardProfile");
        SetDialogVariable("playerStateLevel", static_cast<int>(GetPlayerLevel()));
    }
    if (name == showRank) {
        m_pPanel->SetHasClass("HideRank", !strcmp(value, "false"));
    } else if (name == accountID) {
        m_nAccountID = V_atoi(value);
        m_pProfileAvatar->SetUnderlord(CDACEventSchema::GetActiveSchema()->GetSelectedUnderlord(), 0, 0);
    } else if (name == showParticles) {
        m_bShowParticles = !strcmp(value, "true");
    } else if (name == showName) {
        m_bShowName = !strcmp(value, "true");
    } else if (name == allowActions) {
        m_bAllowActions = !strcmp(value, "true");
    } else if (name == selectedPlayer) {
        m_bSelectedPlayer = !strcmp(value, "true");
    }
    return true;
}
