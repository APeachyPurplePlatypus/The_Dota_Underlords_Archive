// src: server.dll:0x722490 (non-virtual destructor of CGameParticleManager; RTTI .?AVCGameParticleManager@@,
//      called by CGameParticleManagerSystem::GameShutdown server.dll:0x726bf0).
#define SOURCE2_NO_GLOBAL_DELETE // sized delete is the out-of-line operator delete(void*, size_t) server.dll:0xb7f090
#include "../../include/source2/server_dac_particlemgr.h"

CGameParticleManager::~CGameParticleManager()
{
    m_ParticleIndices.PurgeAndDeleteElements();
}
