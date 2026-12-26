#pragma once
// src: RTTI .?AVCPhysicsPropRespawnable@@; data description server.dll:0x929c90 (field names and offsets); Source SDK
//      game/server/props.cpp CPhysicsPropRespawnable (the spawn position and bounds are kept for the respawn).
#include "source2/server_entities.h"

class CPhysicsPropRespawnable : public CPhysicsProp {
public:
    void Spawn(CEntityKeyValues* pKeyValues); // server.dll:0x92a010 (239 B, slot 7)

    Vector m_vOriginalSpawnOrigin; // +0xbe0
    QAngle m_vOriginalSpawnAngles; // +0xbec
    Vector m_vOriginalMins;        // +0xbf8
    Vector m_vOriginalMaxs;        // +0xc04
    float m_flRespawnDuration;     // +0xc10
};
static_assert(offsetof(CPhysicsPropRespawnable, m_vOriginalSpawnOrigin) == 0xbe0, "CPhysicsPropRespawnable::m_vOriginalSpawnOrigin");
static_assert(offsetof(CPhysicsPropRespawnable, m_flRespawnDuration) == 0xc10, "CPhysicsPropRespawnable::m_flRespawnDuration");
