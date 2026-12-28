// src: str "#dac_team_name_%d", "{s:internal_team_name}", "CustomTeamName". The scoreboard and post match panels call both functions
//      (client.dll:0x1744f0, 0x1854e0, 0x23c2b0 the first, 0x1f5eb0, 0x230110, 0x246ba0 the second)
#include <string.h>
#include "source2/client_text_filter.h"
#include "source2/dac_client_player_states.h"
#include "source2/panorama_dialogvars_p22.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) bool V_BasicHtmlEntityEncode(char* pDest, int nDestSize, const char* pIn, int nInSize,
                                                             bool bPreserveWhitespace); // src: imp:tier0.dll!V_BasicHtmlEntityEncode

static const int TEAM_NAME_BUFFER_SIZE = 1024; // guess: name

// guess: name. True when the players gave the team a name.
// Forms compiled: 12 for 0x1582e0 and 4 for its twin 0x1584a0; this loop is the one that gives both. It uses begin(), size() and the
// iterator's operator+ of public protobuf 3.5.1 repeated_field.h (RepeatedPtrField, RepeatedPtrIterator). The shipped code tests the
// null rep_ once and selects the first pointer (0x15830b, 0x1584d3); a range-for calls end() too and branches on the test instead.
static inline bool GetCustomTeamName(EDACLobbyTeam eTeam, const char*& pszTeamName) {
    const CMsgMatchState* pMatchState = g_DACClientSimulation.m_pMatchState;
    if (!pMatchState)
        return false;
    const auto& teams = pMatchState->team_info();
    auto it = teams.begin();
    for (auto end = it + teams.size(); it != end; ++it) {
        if (it->lobby_team() == eTeam) {
            if (it->team_name().empty())
                return false;
            pszTeamName = it->team_name().c_str();
            return true;
        }
    }
    return false;
}

// client.dll:0x1582e0 (434 B). guess: name
void SetTeamNameText(panorama::CLabel* pLabel, EDACLobbyTeam eTeam) {
    const char* pszTeamName;
    if (GetCustomTeamName(eTeam, pszTeamName)) {
        char szEncoded[TEAM_NAME_BUFFER_SIZE] = {};
        V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pszTeamName, static_cast<int>(strlen(pszTeamName)), false);
        static_cast<panorama::CPanel2DDialogVarOps*>(static_cast<panorama::CPanel2D*>(pLabel))
            ->SetDialogVariable("internal_team_name", FilterText(szEncoded));
        pLabel->SetTextWithType("{s:internal_team_name}", 3);
        pLabel->m_pPanel->AddClass("CustomTeamName");
    } else {
        pLabel->SetText(CFmtStr("#dac_team_name_%d", eTeam + 1), 0);
        pLabel->m_pPanel->RemoveClass("CustomTeamName");
    }
}

// client.dll:0x1584a0 (379 B). guess: name
void SetTeamNameVariable(panorama::CPanel2DDialogVarOps* pPanel, const char* pszVariable, EDACLobbyTeam eTeam) {
    const char* pszTeamName;
    if (GetCustomTeamName(eTeam, pszTeamName)) {
        char szEncoded[TEAM_NAME_BUFFER_SIZE] = {};
        V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pszTeamName, static_cast<int>(strlen(pszTeamName)), false);
        pPanel->SetDialogVariable(pszVariable, FilterText(szEncoded));
    } else {
        pPanel->SetDialogVariableLocString(pszVariable, CFmtStr("#dac_team_name_%d", eTeam + 1));
    }
}
