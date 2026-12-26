#include "source2/client_game_particle_manager.h"

// src: RTTI CGameParticleManagerSystem, IGameSystem slot 3
void CGameParticleManagerSystem::GameInit(const EventGameInit_t& msg)
{
    m_pParticleManager = new CDAC_ParticleManager;
}
