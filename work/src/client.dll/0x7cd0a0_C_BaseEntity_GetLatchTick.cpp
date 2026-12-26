// src: client.dll:0x7cd0a0 (268 B). Address stored with the entity in the interpolated variables' constructor call (client.dll:0x7d2e8d,
//      0x7d9e70, 0x30619e); time to ticks as in the public Source SDK TIME_TO_TICKS.
#include "../../include/source2/client_entities.h"
#include "../../include/source2/network_client_service.h"

extern bool g_bInPrediction; // guess: name; client.dll:0x10aeb04

#define TIME_TO_TICKS(dt) ((int)(0.5f + (float)(dt) / g_pClientGlobalVars->m_flTickInterval))

int C_BaseEntity::GetLatchTick(int nUseLatchType, int nLatchType) {
    if (g_bInPrediction && m_bPredictable)
        return TIME_TO_TICKS(ReadClientCurTime());
    if (!nUseLatchType)
        return TIME_TO_TICKS(ReadClientCurTime());

    float flTime;
    switch (nLatchType) {
    case LATCH_TICK_ANIMATION:
        flTime = m_flAnimTime;
        break;
    case LATCH_TICK_SIMULATION:
        flTime = m_flSimulationTime;
        break;
    case LATCH_TICK_SERVER:
        return g_pNetworkClientService->GetNetworkGameClient()->GetServerTick() + 1;
    default:
        return g_pClientGlobalVars->m_nTickCount;
    }
    if (flTime == 0.0f)
        flTime = ReadClientCurTime();
    return TIME_TO_TICKS(flTime);
}
