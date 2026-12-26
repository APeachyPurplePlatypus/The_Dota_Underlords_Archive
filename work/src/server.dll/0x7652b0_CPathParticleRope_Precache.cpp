// src: RTTI CPathParticleRope (vtable slot 5); strings named in particle_system_precache.h; public Source SDK
//      game/server/particle_system.cpp CParticleSystem::Precache
#include "include/CPathParticleRope.h"
#include "include/particle_system_precache.h"

// server.dll:0x7652b0
void CPathParticleRope::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    if (FUN_00b19590(this)) {
        PrecacheEntityEffect(this, m_iszEffectName.m_pString, pContext);
    }
}
