// src: RTTI .?AVCDAC_UI_PuzzleHistogram@@ (handler registered by the constructor client.dll:0x1d72a0); str
//      "puzzle_leaderboard_gold_%u", "puzzle_leaderboard_time_%u", "puzzle_leaderboard_health_%u", "puzzle_leaderboard_units_%u"
#include "source2/client_ui_puzzle_histogram.h"
#include "source2/tier1/utlstring.h"

// The name of the leaderboard a tab shows; empty for an unknown tab.
static CUtlString GetPuzzleLeaderboardName(uint32_t nPuzzleID, int nTab) {
    CUtlString strName;
    switch (nTab) {
    case 1: strName.Format("puzzle_leaderboard_gold_%u", nPuzzleID); break;
    case 2: strName.Format("puzzle_leaderboard_time_%u", nPuzzleID); break;
    case 3: strName.Format("puzzle_leaderboard_health_%u", nPuzzleID); break;
    case 4: strName.Format("puzzle_leaderboard_units_%u", nPuzzleID); break;
    }
    return strName;
}

// client.dll:0x1d8c10
bool CDAC_UI_PuzzleHistogram::OnSteamLeaderboardUpdated(const char* pszLeaderboard) {
    if (GetPuzzleLeaderboardName(m_nPuzzleID, m_nSelectedTab).IsEqual_CaseSensitive(pszLeaderboard))
        UpdateSteamLeaderboard();
    return true;
}
