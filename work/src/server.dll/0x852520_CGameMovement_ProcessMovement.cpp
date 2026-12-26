// src: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::ProcessMovement;
//      server.dll:0x852520 (687 B), imp:tier0.dll!g_VProfCurrentProfile,
//      imp:tier0.dll!?FindOrCreateCounter@CVProfile@@QEAAPEA_KPEBDW4CounterGroup_t@@@Z,
//      str "PlayerMovementTraces", "start %f %f %f", "forward %f\n", "pa start %f", "pa end %f", "end %f %f %f".
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/server_gamemovement.h"

extern ConVar sv_maxspeed; // src: server.dll:0x12863b0 (m_pParent at 0x12863e8)

enum CounterGroup_t
{
    COUNTER_GROUP_DEFAULT = 0,
    COUNTER_GROUP_FUNCTIONS = 1,
    COUNTER_GROUP_TEXTURE_GLOBAL = 2,
    COUNTER_GROUP_TEXTURE_PER_FRAME = 3,
    COUNTER_GROUP_TELEMETRY = 4,
};

class CVProfile
{
public:
    __declspec(dllimport) uint64_t* FindOrCreateCounter(const char* pName, CounterGroup_t group);
};

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

class CVProfCounter
{
public:
    CVProfCounter(const char* pName, CounterGroup_t group = COUNTER_GROUP_DEFAULT)
    {
        m_pCounter = g_VProfCurrentProfile.FindOrCreateCounter(pName, group);
    }
    ~CVProfCounter() {}
    void Increment(int64_t val) { *m_pCounter += val; }
    uint64_t* m_pCounter;
};

// server.dll:0x852520 (687 B)
void CGameMovement::ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove)
{
    CGlobalVarsBase* pGlobals = gpGlobals;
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
    DiffPrint("pa start %f", pPlayer->m_Local.m_vecPunchAngle.x);

    PlayerMove();
    FinishMove();

    DiffPrint("pa end %f", pPlayer->m_Local.m_vecPunchAngle.x);
    DiffPrint("end %f %f %f", mv->GetAbsOrigin().x, mv->GetAbsOrigin().y, mv->GetAbsOrigin().z);

    gpGlobals->m_flFrameTime = flStoreFrametime;
    m_bProcessingMovement = false;

    if (!player->IsHLTV())
    {
        static CVProfCounter s_counter("PlayerMovementTraces", COUNTER_GROUP_DEFAULT);
        s_counter.Increment(m_nTraceCount);
        static CVProfCounter s_counterTelemetry("PlayerMovementTraces", COUNTER_GROUP_TELEMETRY);
        s_counterTelemetry.Increment(m_nTraceCount);
    }
}
