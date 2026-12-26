// src: RTTI .?AVCDACClientSimulation@@ slot 2 (IGameSystem::Shutdown), client.dll:0x66be70
#include "source2/dac_client_simulation.h"

void CDACClientSimulation::Shutdown() {
    for (int i = 0; i < sizeof(m_DefinitionManifests) / sizeof(m_DefinitionManifests[0]); i++) {
        for (int j = 0; j < sizeof(m_DefinitionManifests[i].m_Tiers) / sizeof(m_DefinitionManifests[i].m_Tiers[0]); j++) {
            m_DefinitionManifests[i].m_Tiers[j].FreeManifests();
        }
    }
    g_pDACGameManager->RemoveTrackedObject(static_cast<IDACGameManager::IChangeHandler*>(this));
}
