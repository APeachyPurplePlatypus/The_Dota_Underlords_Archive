// src: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::ProcessMovement;
//      client.dll:0x858400 (449 B, exact-refs / masked)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/client_gamemovement.h"

// client.dll:0x858400 (449 B)
void CGameMovement::ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove)
{
    CGlobalVarsClient* pGlobals = gpGlobals;
    m_nTraceCount = 0;
    float flStoreFrametime = pGlobals->m_flFrameTime;
    pGlobals->m_flFrameTime *= pPlayer->m_flLaggedMovementValue;
    m_vecGroundNormal.Init(0.0f, 0.0f, 1.0f);

    ResetGetWaterContentsForPointCache();

    mv = pMove;
    m_bSpeedCropped = false;
    player = pPlayer;
    mv->m_flMaxSpeed = sv_maxspeed.GetFloat();
    m_bProcessingMovement = true;
    m_bInStuckTest = false;

    DiffPrint("start %f %f %f", mv->GetAbsOrigin().x, mv->GetAbsOrigin().y, mv->GetAbsOrigin().z);
    DiffPrint("forward %f\n", mv->m_flForwardMove);
    DiffPrint("pa start %f", pPlayer->GetPunchAngle().x);

    PlayerMove();
    FinishMove();

    DiffPrint("pa end %f", pPlayer->GetPunchAngle().x);
    DiffPrint("end %f %f %f", mv->GetAbsOrigin().x, mv->GetAbsOrigin().y, mv->GetAbsOrigin().z);

    gpGlobals->m_flFrameTime = flStoreFrametime;
    m_bProcessingMovement = false;
}
