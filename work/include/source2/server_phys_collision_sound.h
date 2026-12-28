#pragma once
// src: public Source SDK 2013 game/server/physics.cpp PhysCollisionSound, baseentity.cpp CBaseEntity::VPhysicsCollision;
//      expanded in server.dll:0x7d7250 and 0x7964c0
#include "server_entities.h"
#include "interfaces/ivphysics2.h"
#include "physics_game_system.h"
#include "server_physics_impact_damage.h"
#include "server_physics_object.h"
#include "surface_game_props.h"

inline void PhysCollisionSound(CBaseEntity* pEntity, IPhysicsObjectBody* pPhysObject, int surfaceProps, int surfacePropsHit, float volume, float speed) {
    int nEntityIndex;
    CPhysicsGameSystem* pPhysics = g_pPhysicsGameSystem;
    pEntity->QueryEntIndex(&nEntityIndex);
    pPhysics->AddImpactSound(pEntity, nEntityIndex, pPhysObject, surfaceProps, surfacePropsHit, volume, speed);
}

// The volume grows with the square of the speed and is full at 320 units per second
inline float ImpactVolume(float flSpeed, float flScale) {
    float volume = flSpeed * flSpeed * flScale;
    return volume < 1.0f ? volume : 1.0f;
}

constexpr float IMPACT_VOLUME_PER_SPEED_SQUARED = 1.0f / (320.0f * 320.0f);
