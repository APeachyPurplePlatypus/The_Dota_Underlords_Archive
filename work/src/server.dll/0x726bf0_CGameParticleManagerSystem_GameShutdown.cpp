// src: server.dll:0x726bf0 (CGameParticleManagerSystem vtable 0xef4210 slot 4; RTTI .?AVCGameParticleManagerSystem@@)
#define SOURCE2_NO_GLOBAL_DELETE // the shipped sized delete is the out-of-line operator delete(void*, size_t) server.dll:0xb7f090
#include "../../include/source2/server_game_particle_manager_system.h"

void CGameParticleManagerSystem::GameShutdown(const EventGameShutdown_t& msg)
{
    delete m_pParticleManager;
    m_pParticleManager = nullptr;
}
