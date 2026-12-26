// src: RTTI (`??_7CTeam@@6B@`, `??_7CInfoDynamicShadowHint@@6B@`);
//      schema (`work/schemas/server.dll.json`: `CTeam` 0x508, `CTeam::m_aSpawnPoints` @ +0x440,
//      `CInfoDynamicShadowHint` 0x458).
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CTeam::AddSpawnpoint & CInfoDynamicShadowHint::Spawn using shared server_entities.h.

#include "../../include/source2/server_entities.h"

void CTeam::AddSpawnpoint(CTeamSpawnPoint* pSpawnPoint) {
    UtlVector_AddToTail(m_aSpawnPoints, pSpawnPoint);
}

void CInfoDynamicShadowHint::Spawn() {
    BaseSpawn();
    UtlVector_AddToTail(g_vecDynamicShadowHints, this);
}
