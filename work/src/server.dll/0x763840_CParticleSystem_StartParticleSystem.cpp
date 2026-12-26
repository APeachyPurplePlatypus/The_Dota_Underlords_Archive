// src: public Source SDK game/server/particle_system.cpp CParticleSystem::StartParticleSystem; schema CParticleSystem;
//      called by StartParticleSystemThink (server.dll:0x763730)
#include "source2/server_particle_system.h"

// The current time, 0 before the globals exist. guess: name
inline float GetCurrentTime() {
    const CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x763840
void CParticleSystem::StartParticleSystem() {
    if (Server_WearableIsEntityActive(this) && !m_bActive) {
        m_flStartTime = GetCurrentTime();
        m_bActive = true;
        ReadControlPointEnts();
    }
}
