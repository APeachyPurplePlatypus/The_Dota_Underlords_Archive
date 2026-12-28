// src: RTTI CDACWorldParticleSystem, client.dll:0x633270, C_BaseEntity slot 10
#define CLIENT_DLL
#include "source2/client_dac_worldparticles.h"
#include "source2/client_glow_object_manager.h"
#include "source2/client_beam.h"
#include "source2/client_entity_handle_lookup.h"

// src: guess - C_DACWorldParticleManager::m_vecDynamicParticles (client.dll:0x633710)
using WorldParticleHandle = CHandle<CDACWorldParticleSystem>;
extern CUtlVector<WorldParticleHandle> g_vecDynamicParticles; // src: client.dll:0x10ae8b0

static bool operator==(const WorldParticleHandle& lhs, const WorldParticleHandle& rhs) {
    return ClientEntityFromHandle(lhs) == ClientEntityFromHandle(rhs);
}

void CDACWorldParticleSystem::UpdateOnRemove() {
    constexpr int dynamicParticleType = 2;
    constexpr int notFound = -1;
    if (m_nType == dynamicParticleType) {
        WorldParticleHandle system;
        SetHandlePartsFromEntity(system, this);
        auto& dynamicParticles = g_vecDynamicParticles;
        const int index = dynamicParticles.Find(system);
        const bool hasEntry = index != notFound && dynamicParticles.Count() > 0;
        if (hasEntry) {
            if (index != dynamicParticles.Count() - 1)
                dynamicParticles[index] = dynamicParticles.end()[-1];
            --dynamicParticles.m_Size;
        }
    }

    auto* particleProperty = reinterpret_cast<CBeamParticleProperty*>(m_Particles);
    auto* effect = reinterpret_cast<CNewParticleEffect*>(m_hParticleEffect.m_pOwner);
    particleProperty->StopEmissionAndDestroyImmediately(effect);

    if (m_bGlowRegistered) {
        const uint32_t handle = GetEntityRefEHandle(this).m_Index;
        if (g_pGlowObjectManager)
            g_pGlowObjectManager->UnregisterGlowObject(handle);
    }
    C_BaseEntity::UpdateOnRemove();
}
