// src: RTTI .?AVC_Beam@@ (client.dll vtable 0xe65500, slot 10)
// Reconstructed Source 2 client C_Beam method:
//   UpdateOnRemove (0x7bdcb0, 134 B; Source SDK name).

#include "../../include/source2/client_beam.h"
#define CLIENT_DLL
#include "../../include/source2/entity_spawner.h"

// client.dll:0x7bdcb0 (134 B)
void C_Beam::UpdateOnRemove() {
    if (m_pBeamEffect) {
        static_cast<CBeamParticleProperty*>(static_cast<void*>(m_Particles))->StopEmissionAndDestroyImmediately(m_pBeamEffect);
    }
    if (m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pBeamGlowManager) {
            g_pBeamGlowManager->UnregisterGlowObject(hEntity);
        }
    }
    Beam_BaseUpdateOnRemove(this);
}
