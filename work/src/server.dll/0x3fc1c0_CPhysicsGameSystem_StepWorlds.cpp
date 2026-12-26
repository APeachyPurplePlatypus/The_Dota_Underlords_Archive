// src: str "phys_timescale" and "sv_phys_enabled" (ConVars), class name of physics_game_system.h
// server.dll:0x3fc1c0 (491 B), 0x3fc3b0 (312 B): the two halves of a simulation step of every world. guess: names
#include <intrin.h>

#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/physics_game_system.h"
#include "../../include/source2/interfaces/iapplication.h"
#include "../../include/source2/interfaces/ivphysics2.h"

extern ConVar phys_timescale; // src: server.dll:0x1279170
extern ConVar sv_phys_enabled; // src: server.dll:0x1278e90
extern void* g_pPhysicsDebugOverlay; // src: server.dll:0x12b36a0

// server.dll:0x3fc1c0
void CPhysicsGameSystem::StepWorlds(void* pArgument) {
    int nWorldCount = m_mapSpawnGroupWorlds.Count();
    if (!nWorldCount || !sv_phys_enabled.GetInt())
        return;

    uint64_t nStart = __rdtsc();
    void** ppWorlds = (void**)stackalloc(nWorldCount * sizeof(void*));
    int nWorld = 0;
    int nFlags = 0;
    for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
        if (!m_mapSpawnGroupWorlds.IsValidIndex(i))
            continue;
        ppWorlds[nWorld++] = m_mapSpawnGroupWorlds[i].m_pWorld;
        nFlags |= m_mapSpawnGroupWorlds[i].m_bFlag18;
    }

    g_pPhysics2->SimulatePhysicsStep(ppWorlds, nWorldCount, m_flTimeStep * phys_timescale.GetFloat(), m_nSubSteps, pArgument);

    if (nFlags && g_pApplication->GetRunMode() != 2) {
        for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
        if (!m_mapSpawnGroupWorlds.IsValidIndex(i))
            continue;
            if (m_mapSpawnGroupWorlds[i].m_bFlag18) {
                m_mapSpawnGroupWorlds[i].m_pWorld->DrawDebug(g_pPhysicsDebugOverlay);
                m_bFlushPending = true;
            }
        }
    }

    m_pStepTimes->m_Step.AddCall(__rdtsc() - nStart);
}

// server.dll:0x3fc3b0
void CPhysicsGameSystem::FinishStepWorlds() {
    uint64_t nStart = __rdtsc();
    int nWorldCount = m_mapSpawnGroupWorlds.Count();
    void** ppWorlds = (void**)stackalloc(nWorldCount * sizeof(void*));
    int nWorld = 0;
    for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
        if (!m_mapSpawnGroupWorlds.IsValidIndex(i))
            continue;
        ppWorlds[nWorld++] = m_mapSpawnGroupWorlds[i].m_pWorld;
    }

    g_pPhysics2->FinishPhysicsStep(ppWorlds, nWorldCount, m_flTimeStep * phys_timescale.GetFloat(), m_nSubSteps);

    m_pStepTimes->m_FinishStep.AddCall(__rdtsc() - nStart);
}
