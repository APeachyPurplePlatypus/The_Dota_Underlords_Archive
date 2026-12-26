// server.dll:0x1dc160 (107 B), CDAC_GM_Duos vtable slot 53
// src: guess - the game ends when at most one team remains alive.
#include "source2/server_gamemodes.h"

bool CDAC_GM_Duos::DoesGameMeetModeEndCriteria() const
{
    const auto& teams = m_mapLobbyTeamToPlayerStatePair;
    int nAlive = 0;
    for (int i = 0; i < teams.MaxElement(); ++i) {
        if (!teams.IsValidIndex(i))
            continue;

        if (teams[i].first->m_pHealth->m_nHealth > 0)
            ++nAlive;
    }
    return nAlive <= 1;
}
