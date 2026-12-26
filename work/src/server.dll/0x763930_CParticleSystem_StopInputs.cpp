// src: str "InputStop" / "InputDestroy" / "InputStopEndCap" (CParticleSystem data description names the three bodies);
//      Source SDK game/server/particle_system.cpp: InputStop / InputDestroy / InputStopEndCap =
//      StopParticleSystem( STOP_NORMAL / STOP_DESTROY_IMMEDIATELY / STOP_PLAY_ENDCAP ). This build makes the
//      entity-is-live test (server.dll:0xb19590) first.
#include "../../include/source2/server_particle_system.h"

// server.dll:0x763930 (128 B, 3 chunks)
void CParticleSystem::InputStop(inputdata_t& inputdata)
{
    if (Server_WearableIsEntityActive(this)) {
        StopParticleSystem(STOP_NORMAL);
    }
}

// server.dll:0x7639b0 (128 B, 3 chunks)
void CParticleSystem::InputDestroy(inputdata_t& inputdata)
{
    if (Server_WearableIsEntityActive(this)) {
        StopParticleSystem(STOP_DESTROY_IMMEDIATELY);
    }
}

// server.dll:0x763a30 (128 B, 3 chunks)
void CParticleSystem::InputStopEndCap(inputdata_t& inputdata)
{
    if (Server_WearableIsEntityActive(this)) {
        StopParticleSystem(STOP_PLAY_ENDCAP);
    }
}
