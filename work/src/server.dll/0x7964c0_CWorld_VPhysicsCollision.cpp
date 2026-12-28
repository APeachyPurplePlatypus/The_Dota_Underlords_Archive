// src: RTTI .?AVCWorld@@ slot 61; public Source SDK 2013 game/server/baseentity.cpp CBaseEntity::VPhysicsCollision
// The world only makes the sound, with a volume of the surface that was hit.
#define GAME_DLL
#include "source2/server_phys_collision_sound.h"
#include "source2/server_world.h"

enum { MOTION_TYPE_STATIC = 2 }; // guess: name, the ideal motion type of server_disable_motion.h

// server.dll:0x7964c0 (289 B)
void CWorld::VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) {
    int otherIndex = !index;
    if (pEvent->pObjects[otherIndex]->GetMotionType() != MOTION_TYPE_STATIC)
        return;

    const surfacedata_t* pprops = g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(pEvent->surfaceProps[index], 0);
    float flVolumeScale = pprops->m_flWorldImpactVolume;
    if (flVolumeScale <= 0.0f)
        return;

    float speed = pEvent->collisionSpeed;
    PhysCollisionSound(this, pEvent->pObjects[index], pEvent->surfaceProps[index], pEvent->surfaceProps[otherIndex],
                       ImpactVolume(speed, flVolumeScale * IMPACT_VOLUME_PER_SPEED_SQUARED), speed);
}
