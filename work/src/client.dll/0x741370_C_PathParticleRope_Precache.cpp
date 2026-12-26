// src: RTTI C_PathParticleRope (vtable slot 5); strings named in particle_system_precache.h; public Source SDK
//      game/server/particle_system.cpp CParticleSystem::Precache
#include "include/c_path_particle_rope.h"
#include "../server.dll/include/particle_system_precache.h"

// client.dll:0x741370
void C_PathParticleRope::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    if (IsEntityInterpolating()) {
        PrecacheEntityEffect(this, m_iszEffectName.m_pString, pContext);
    }
}
