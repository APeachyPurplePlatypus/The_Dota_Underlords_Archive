// src: guess - client.dll:0x0d90a0 switches the postgame page to "ScoreboardPage".
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_ui_scoreboard.h"
#include "source2/client_dac_postgame.h"
#include "source2/dac_client_simulation.h"
#include "source2/tier0/basetypes.h"

static void SetMatchStats(CDAC_UI_Scoreboard& scoreboard, const CMsgPublicPostMatchStats& stats) {
    if (scoreboard.m_nMatchID != stats.match_id()) {
        scoreboard.m_nMatchID = stats.match_id();
        for (auto section : scoreboard.m_vecContainers)
            section->m_pPanel->RemoveAndDeleteChildren();
    }
    if (&stats != &scoreboard.m_PostMatchStats) {
        scoreboard.m_PostMatchStats.Clear();
        scoreboard.m_PostMatchStats.MergeFrom(stats);
    }
    scoreboard.OnUpdateLeaderboard();
}

static void SelectLastRound(CDAC_UI_Scoreboard& scoreboard) {
    int nRounds = 0;
    for (const auto& player : scoreboard.m_PostMatchStats.players())
        nRounds = Max(nRounds, player.rounds_size());
    scoreboard.m_nSelectedRound = Max(0, nRounds - 1);
    scoreboard.OnUpdateLeaderboard();
}

bool CDAC_DB_Page_PostGame::OnShowScoreboard() {
    m_bScoreboardShown = true;
    m_pPanel->SwitchClass("Page", "ScoreboardPage");
    SetMatchStats(*m_pScoreboard, g_DACClientSimulation.m_PublicPostMatchStats);
    m_pScoreboard->m_pSectionScrollable->SetHorizontalScrollPosition(0.0f, true);
    SelectLastRound(*m_pScoreboard);
    return true;
}
