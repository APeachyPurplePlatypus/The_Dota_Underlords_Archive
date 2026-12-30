#define SOURCE2_NO_GLOBAL_DELETE // client.dll:0x6e87f4 calls sized operator delete.
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_ui_panel_particles.h"
#include "source2/client_game_particle_manager.h"

// The reference list starts at the effect itself. Shutdown callbacks can change the reference.
static CNewParticleEffect* GetManagedEffect(const ManagedParticle_t* particle) {
    return reinterpret_cast<CNewParticleEffect*>(particle->m_Effect.m_pList);
}

static C_BaseEntity* GetEffectOwner(const CNewParticleEffect* effect) {
    if (!effect->m_pOwnerEntity)
        return nullptr;
    const auto encodedHandle = reinterpret_cast<uintptr_t>(effect->m_pOwnerEntity);
    return ClientEntityFromHandle(CEntityHandle(static_cast<uint32_t>(encodedHandle)));
}

static void StopManagedEffect(ManagedParticle_t* particle, bool immediately) {
    auto effect = GetManagedEffect(particle);
    if (!effect)
        return;

    static_cast<IParticleCollectionSceneObject*>(effect->m_pCollection)->SetFreeze(false);
    effect = GetManagedEffect(particle);
    if (C_BaseEntity* owner = GetEffectOwner(effect)) {
        auto property = reinterpret_cast<CParticleProperty*>(owner->m_Particles);
        property->StopEmission(effect, true, true, immediately, !immediately);
        if (immediately)
            GetManagedEffect(particle)->MarkDestroyImmediately();
    } else {
        effect->StopEmission(false, immediately, true, true);
    }
}

// src: guess - client.dll:0x6e8610 stops and removes the indexed client effect.
void CGameParticleManager::DestroyParticle(ParticleIndex_t index, bool immediately) {
    ManagedParticle_t* particle = nullptr;
    for (int i = 0; i < m_Particles.Count(); ++i) {
        if (index.m_Data == m_Particles[i]->m_Index.m_Data) {
            particle = m_Particles[i];
            break;
        }
    }
    if (!particle)
        return;

    StopManagedEffect(particle, immediately);
    m_Particles.FindAndRemove(particle);
    delete particle;
}
