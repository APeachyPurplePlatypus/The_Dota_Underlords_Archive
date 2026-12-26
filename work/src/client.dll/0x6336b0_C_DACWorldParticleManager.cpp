// src: RTTI (.?AVC_DACWorldParticleManager@@ in client.dll:0x6336b0)
// Reconstructed C_DACWorldParticleManager::Shutdown.

#include "../../include/source2/client_dac_world_particle_manager.h"

void C_DACWorldParticleManager::Shutdown() {
    m_vecParticles.Purge();
    m_bActive = false;
}
