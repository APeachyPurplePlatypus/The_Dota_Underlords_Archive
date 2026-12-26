// src: RTTI .?AVCDAC_UI_Scoreboard@@ (handler registered by the constructor client.dll:0x1f4b30)
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_ui_scoreboard.h"
#include "source2/tier0/basetypes.h"

// client.dll:0x1f5d70
bool CDAC_UI_Scoreboard::OnChangeRound(int nDelta) {
    int nRounds = 0;
    m_nSelectedRound += nDelta;
    int nSelectedRound = m_nSelectedRound;
    for (const CMsgPublicPostMatchStats_PlayerInfo& player : m_PostMatchStats.players())
        nRounds = Max(nRounds, player.rounds_size());
    const int nLastRound = nRounds - 1;
    if (nSelectedRound < 0)
        nSelectedRound = 0;
    else if (nSelectedRound > nLastRound)
        nSelectedRound = nLastRound;
    m_nSelectedRound = nSelectedRound;
    OnUpdateLeaderboard();
    return true;
}
