// src: str "cl_phys_timescale" (ConVar), class name of physics_game_system.h. guess: name of the function
// The client copy of work/src/server.dll/0x3fc1c0_CPhysicsGameSystem_StepWorlds.cpp, second function (CLIENT_DLL: + 0x18 bytes).
// The first half (0x2bcea0) is open: it calls 0x6d9ba0 without the argument that link-time optimization removed.
#define CLIENT_DLL
#include <intrin.h>

#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/physics_game_system.h"
#include "../../include/source2/interfaces/ivphysics2.h"

extern ConVar cl_phys_timescale; // src: client.dll:0x114fe70

// client.dll:0x2bd0b0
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

    g_pPhysics2->FinishPhysicsStep(ppWorlds, nWorldCount, m_flTimeStep * cl_phys_timescale.GetFloat(), m_nSubSteps);

    m_pStepTimes->m_FinishStep.AddCall(__rdtsc() - nStart);
}
