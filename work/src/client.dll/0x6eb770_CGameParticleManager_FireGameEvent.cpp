#include "source2/client_game_particle_manager.h"

// src: RTTI CGameParticleManager, IGameEventListener2 slot 1, str "demo_skip"
void CGameParticleManager::FireGameEvent(IGameEvent* event)
{
    if (strcmp("demo_skip", event->GetName()) != 0)
        return;

    const int firstLocalIndex = 1 << 24;
    for (int i = m_Particles.Count() - 1; i >= 0; --i) {
        GameParticleEntry* particle = m_Particles[i];
        if (static_cast<int>(particle->m_Index.m_Data) < firstLocalIndex)
            DestroyParticle(particle->m_Index, false);
    }
}
