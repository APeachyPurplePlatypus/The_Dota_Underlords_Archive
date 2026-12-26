// src: RTTI - CTeam slot 216, adjacent to AddSpawnpoint.
// src: guess - remove the first matching spawn point, preserving spawn order.
#include "source2/server_entities.h"

void CTeam::RemoveSpawnpoint(CTeamSpawnPoint* pSpawnPoint) {
    for (int i = 0; i < m_aSpawnPoints.Count(); ++i) {
        if (m_aSpawnPoints[i] == pSpawnPoint) {
            m_aSpawnPoints.Remove(i);
            return;
        }
    }
}
