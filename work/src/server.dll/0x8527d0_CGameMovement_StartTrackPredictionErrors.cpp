// src: SDK IGameMovement::StartTrackPredictionErrors, server CDCGGameMovement slot 5.
// The client implementation at 0x8585d0 also skips HLTV players.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_gamemovement.h"

void CGameMovement::StartTrackPredictionErrors(CBasePlayer* pPlayer)
{
    if (!pPlayer->IsHLTV())
        player = pPlayer;
}
