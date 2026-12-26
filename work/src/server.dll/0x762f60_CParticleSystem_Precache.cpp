// src: RTTI CParticleSystem (vtable slot 5); strings named in particle_system_precache.h; public Source SDK
//      game/server/particle_system.cpp CParticleSystem::Precache
#include "source2/server_particle_system.h"
#include "include/particle_system_precache.h"

// server.dll:0x762f60
void CParticleSystem::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    if (Server_WearableIsEntityActive(this)) {
        PrecacheEntityEffect(this, m_iszEffectName.m_pString, pContext);
        if (m_szSnapshotFileName[0] != '\0')
            pContext->m_pManifest->AddParticleSystem(m_szSnapshotFileName); // the same manifest call takes snapshot files
    }
}
