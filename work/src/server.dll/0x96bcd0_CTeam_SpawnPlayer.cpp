// src: RTTI .?AVCTeam@@ slot 217; Source SDK game/server/team.cpp CTeam::SpawnPlayer.
#include "source2/server_team_spawnpoint.h"
#include "source2/vstdlib_random.h"

// server.dll:0x96bcd0 (337 B)
CBaseEntity* CTeam::SpawnPlayer(CBasePlayer* pPlayer) {
    if (m_aSpawnPoints.Count() == 0)
        return nullptr;

    // Randomize the start spot
    int iSpawn = m_iLastSpawn + random->RandomInt(1, 3);
    if (iSpawn >= m_aSpawnPoints.Count())
        iSpawn -= m_aSpawnPoints.Count();
    int iStartingSpawn = iSpawn;

    // Now loop through the spawnpoints and pick one
    int loopCount = 0;
    do {
        if (iSpawn >= m_aSpawnPoints.Count()) {
            ++loopCount;
            iSpawn = 0;
        }

        // check if pSpot is valid, and that the player is on the right team
        if ((loopCount > 3) || m_aSpawnPoints[iSpawn]->IsValid(pPlayer)) {
            m_aSpawnPoints[iSpawn]->m_OnPlayerSpawn.FireOutput(pPlayer, m_aSpawnPoints[iSpawn]);

            m_iLastSpawn = iSpawn;
            return m_aSpawnPoints[iSpawn];
        }

        iSpawn++;
    } while (iSpawn != iStartingSpawn); // loop if we're not back to the start

    return nullptr;
}
