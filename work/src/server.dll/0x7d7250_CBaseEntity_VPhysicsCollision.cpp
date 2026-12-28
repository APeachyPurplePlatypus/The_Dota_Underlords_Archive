// src: public Source SDK 2013 game/server/baseentity.cpp CBaseEntity::VPhysicsCollision, physics.cpp PhysCollisionScreenShake
#define GAME_DLL
#include "source2/server_phys_collision_sound.h"

extern ConVar collision_shake_amp;  // src: server.dll:0x12886f0
extern ConVar collision_shake_freq; // src: server.dll:0x1288790
extern ConVar collision_shake_time; // src: server.dll:0x1288820

extern CUtlStringToken g_SilentMaterialToken; // src: server.dll:0x11f8338 (0xb73893f2, text not known); guess: name, the material 'X' of the SDK

enum { MOVETYPE_VPHYSICS = 6 };                             // public Source SDK const.h
enum ShakeCommand_t { SHAKE_START = 0 };                    // public Source SDK shake.h
enum { FVPHYSICS_PENETRATING = 0x0040 };                    // public Source SDK vphysics_interface.h
constexpr float VPHYSICS_LARGE_OBJECT_MASS = 500.0f;        // public Source SDK vphysics_interface.h

void UTIL_ScreenShake(const Vector& center, float amplitude, float frequency, float duration, float radius, ShakeCommand_t eCommand,
                      bool bAirShake);                                 // src: server.dll:0x9894a0
void PhysCollisionDust(gamevcollisionevent_t* pEvent, surfacedata_t* phit); // src: server.dll:0x8b15e0

inline float clamp(float val, float minVal, float maxVal) { // public Source SDK mathlib.h
    float flAtLeastMin = val > minVal ? val : minVal;
    return flAtLeastMin < maxVal ? flAtLeastMin : maxVal;
}

// src: public Source 2 SDK tier1/utlstringtoken.h; the shared type leaves it out because the hash tables compare the other way round
inline bool operator==(const CUtlStringToken& token, const CUtlStringToken& other) { return other.m_nHashCode == token.m_nHashCode; }

inline bool IsSilentMaterial(const surfacedata_t* pSurface) { return GetSurfaceGameProps(pSurface).m_MaterialToken == g_SilentMaterialToken; }

inline void PhysCollisionScreenShake(gamevcollisionevent_t* pEvent, int index) {
    int otherIndex = !index;
    float mass = pEvent->pObjects[index]->GetMass();
    if (mass >= VPHYSICS_LARGE_OBJECT_MASS && pEvent->pObjects[otherIndex]->IsStatic() &&
        !(pEvent->pObjects[index]->GetGameFlags() & FVPHYSICS_PENETRATING)) {
        if (pEvent->collisionSpeed > 30 && pEvent->deltaCollisionTime > 0.25f) {
            Vector vecPos;
            pEvent->pInternalData->GetContactPoint(vecPos);

            mass = clamp(mass, VPHYSICS_LARGE_OBJECT_MASS, 2000.0f);
            float impulse = pEvent->collisionSpeed * mass;
            float amplitude = impulse * (collision_shake_amp.GetFloat() / (30.0f * VPHYSICS_LARGE_OBJECT_MASS));
            UTIL_ScreenShake(vecPos, amplitude, collision_shake_freq.GetFloat(), collision_shake_time.GetFloat(), amplitude * 60, SHAKE_START, false);
        }
    }
}

// server.dll:0x7d7250 (700 B)
void CBaseEntity::VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) {
    int otherIndex = !index;
    CBaseEntity* pHitEntity = pEvent->pEntities[otherIndex];
    if (!pHitEntity)
        return;

    // Don't make sounds / effects if neither entity is MOVETYPE_VPHYSICS. The game physics should have done so.
    if (m_MoveType != MOVETYPE_VPHYSICS && pHitEntity->m_MoveType != MOVETYPE_VPHYSICS)
        return;

    if (pEvent->deltaCollisionTime < 0.5f && pHitEntity == this)
        return;

    // don't make noise for hidden/invisible/sky materials
    surfacedata_t* phit = g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(pEvent->surfaceProps[otherIndex], 0);
    const surfacedata_t* pprops = g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(pEvent->surfaceProps[index], 0);
    if (IsSilentMaterial(phit) || IsSilentMaterial(pprops))
        return;

    float speed = pEvent->collisionSpeed;
    IPhysicsObjectBody* pObject = pEvent->pObjects[index];
    PhysCollisionSound(this, pObject, pEvent->surfaceProps[index], pEvent->surfaceProps[otherIndex],
                       ImpactVolume(speed, IMPACT_VOLUME_PER_SPEED_SQUARED), speed);
    PhysCollisionScreenShake(pEvent, index);
    PhysCollisionDust(pEvent, phit);
}
