// src: RTTI (.?AVC_ParticleSystem@@ in client.dll:0x73f0c0)
// Reconstructed C_ParticleSystem methods: PreDataUpdate.

#include "../../include/source2/client_particle_system.h"

void C_ParticleSystem::PreDataUpdate(int32_t nUpdateType) {
    m_bOldActive = m_bActive;
    if (Particle_UpdateDataChangeEvent(this, nUpdateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(nUpdateType);
    }
    if (nUpdateType == 0) {
        m_flFirstReceivedTime = g_pParticleTimeManager->GetCurrentTime();
        OnFirstReceived();
    }
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
}
