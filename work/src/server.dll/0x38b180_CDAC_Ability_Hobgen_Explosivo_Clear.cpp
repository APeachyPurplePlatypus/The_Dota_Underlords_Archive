// src: RTTI CDAC_Ability_Hobgen_Explosivo, server.dll vtable slot 244 (file offset 0xe0e0a0).
// src: guess - OnChannelFinish follows the shared CDAC_Ability slot name and signature.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_abilities.h"

void CDAC_Ability_Hobgen_Explosivo::OnChannelFinish(float flChannelTime)
{
    if (m_nFXIndex.m_Data != -1u)
        g_pDACParticleManager->DestroyParticle(m_nFXIndex, true);

    m_nFXIndex = ParticleIndex_t();
}
