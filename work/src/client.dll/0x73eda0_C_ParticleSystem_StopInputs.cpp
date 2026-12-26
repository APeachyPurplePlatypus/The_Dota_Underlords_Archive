// src: str "InputStop" / "InputDestroy" / "InputStopEndCap" (C_ParticleSystem data description client.dll:0x73ffbb names
//      the three bodies); Source SDK game/server/particle_system.cpp:
//      `void CParticleSystem::StopParticleSystem( int nStopType ) { m_bActive = false; m_nStopType = nStopType; }` and
//      InputStop / InputDestroy / InputStopEndCap = StopParticleSystem( STOP_NORMAL / STOP_DESTROY_IMMEDIATELY /
//      STOP_PLAY_ENDCAP ). The client copies act only while the entity passes the check at client.dll:0xa68690 and
//      then update the client effect.
#include "../../include/source2/client_particle_system.h"

// src: Source SDK particle_system.h
enum { STOP_NORMAL = 0, STOP_DESTROY_IMMEDIATELY, STOP_PLAY_ENDCAP };

// The two members are networked variables: a store is skipped when the value is already there.
inline void StopParticleSystem(C_ParticleSystem* pSystem, int nStopType)
{
    if (pSystem->m_bActive != false) {
        pSystem->m_bActive = false;
    }
    if (pSystem->m_nStopType != nStopType) {
        pSystem->m_nStopType = nStopType;
    }
    pSystem->UpdateParticleEffectState();
}

// client.dll:0x73eda0 (72 B)
void C_ParticleSystem::InputStop(inputdata_t& inputdata)
{
    if (IsEntityInterpolating()) {
        StopParticleSystem(this, STOP_NORMAL);
    }
}

// client.dll:0x73edf0 (72 B)
void C_ParticleSystem::InputDestroy(inputdata_t& inputdata)
{
    if (IsEntityInterpolating()) {
        StopParticleSystem(this, STOP_DESTROY_IMMEDIATELY);
    }
}

// client.dll:0x73ee40 (72 B)
void C_ParticleSystem::InputStopEndCap(inputdata_t& inputdata)
{
    if (IsEntityInterpolating()) {
        StopParticleSystem(this, STOP_PLAY_ENDCAP);
    }
}
