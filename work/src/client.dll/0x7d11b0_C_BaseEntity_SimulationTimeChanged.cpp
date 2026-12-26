// FUN_7d11b0 / FUN_7d1170: network change handlers; FUN_7d11b0 is the one for C_BaseEntity::m_flSimulationTime (schema +0x2e4);
// raises m_bSimulationTimeChanged (+0x4cb). Called with (unused, entity, new value).
// src: schema client.dll C_BaseEntity (m_flSimulationTime, m_bSimulatedEveryTick, m_bSimulationTimeChanged)
// The globals field read at +0x14 is maxClients (SDK: gpGlobals->maxClients == 1).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/client_entities.h"

void FUN_262c50(C_BaseEntity* pEntity, int nArg); // src: client.dll:0x262c50 (unnamed callee)
void FUN_262040(C_BaseEntity* pEntity, float flTime, int nArg); // src: client.dll:0x262040 (unnamed callee)

// FUN_7d1170: the matching handler for C_BaseEntity::m_flAnimTime (+0x2e0) -> m_bAnimTimeChanged (+0x4ca)
void FUN_7d1170(void* pUnused, C_BaseEntity* pEntity, const float* pNewValue)
{
    if (*pNewValue == pEntity->m_flAnimTime)
        return;
    FUN_262040(pEntity, *pNewValue, 1);
    pEntity->m_bAnimTimeChanged = true;
}

void FUN_7d11b0(void* pUnused, C_BaseEntity* pEntity, const float* pNewValue)
{
    float flSimTime = *pNewValue;
    if (flSimTime == pEntity->m_flSimulationTime)
        return;

    CGlobalVarsClient* pGlobals = g_pClientGlobalVars;
    if (pGlobals && pGlobals->m_nMaxClients == 1 && pEntity->m_bSimulatedEveryTick)
        flSimTime = 0.0f;
    if (flSimTime != pEntity->m_flSimulationTime)
        pEntity->m_flSimulationTime = flSimTime;

    FUN_262c50(pEntity, 1);
    pEntity->m_bSimulationTimeChanged = true;
}
