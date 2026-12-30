#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/model_state_physics.h"
#include "source2/physics_game_system.h"

// src: guess - CModelState::DoSetupCloth clears an existing m_hCloth2 here (client.dll:0x76de79).
void CModelState::DestroyCloth(CSkeletonInstance* pOwner)
{
    if (!m_pSkeletonSource)
        return;

    g_pPhysicsGameSystem->RemoveClothUpdater(pOwner);
    m_pSkeletonSource->SetClothBinding(nullptr, 0);

    auto* physics = g_pPhysicsGameSystem;
    const auto* entity = static_cast<CEntityInstance*>(pOwner->m_pOwner);
    auto* group = physics->FindSpawnGroupWorld(entity->m_worldGroupId);
    auto* world = group ? group->m_pWorld : nullptr;
    world->DestroyCloth(m_pSkeletonSource);
    m_pSkeletonSource = nullptr;
    m_nClothUpdateFlags = 0;
}
