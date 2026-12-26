// src: RTTI .?AVCPhysicsPropRespawnable@@ slot 7; Source SDK game/server/props.cpp CPhysicsPropRespawnable::Spawn.
#include "source2/server_prop_respawnable.h"

void PhysicsPropSpawn(CPhysicsProp* pSelf, CEntityKeyValues* pKeyValues); // src: server.dll:0x924830 (slot 7 of .?AVCPhysicsProp@@)

// server.dll:0x92a010 (239 B)
void CPhysicsPropRespawnable::Spawn(CEntityKeyValues* pKeyValues) {
    PhysicsPropSpawn(this, pKeyValues);

    m_vOriginalSpawnOrigin = m_pGameSceneNode->GetAbsOrigin();
    m_vOriginalSpawnAngles = m_pGameSceneNode->GetAbsAngles();
    m_vOriginalMins = m_Collision.m_vecMins;
    m_vOriginalMaxs = m_Collision.m_vecMaxs;

    if (m_flRespawnDuration == 0.0f)
        m_flRespawnDuration = 60.0f;

    SetOwnerEntity(nullptr);
}
