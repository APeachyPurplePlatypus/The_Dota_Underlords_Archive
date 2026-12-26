// src: RTTI C_ParticleSystem (vtable slot 5); strings named in particle_system_precache.h; public Source SDK
//      game/server/particle_system.cpp CParticleSystem::Precache
#include "source2/client_particle_system.h"
#include "../server.dll/include/particle_system_precache.h"

// client.dll:0x73e2f0
void C_ParticleSystem::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    if (IsEntityInterpolating()) {
        PrecacheEntityEffect(this, m_iszEffectName.m_pString, pContext);
        if (m_szSnapshotFileName[0] != '\0')
            pContext->m_pManifest->AddParticleSystem(m_szSnapshotFileName); // the same manifest call takes snapshot files
    }
}
