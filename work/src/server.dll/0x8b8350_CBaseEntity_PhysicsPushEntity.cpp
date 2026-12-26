// src: public Source SDK game/server/physics_main.cpp CBaseEntity::PhysicsPushEntity, PhysicsCheckSweep, Physics_TraceEntity.
#include "source2/server_entities.h"
#include "source2/gamemovement.h"

#define DMG_GENERIC 0                 // public Source SDK shareddefs.h
#define CONTENTS_MONSTER 0x80000ull   // guess: the bit of the default mask 0x83001 that PhysicsCheckSweep takes out

void UTIL_TraceEntity(CBaseEntity* pEntity, const Vector& vecAbsStart, const Vector& vecAbsEnd, uint64_t mask, CGameTrace* ptr); // src: server.dll:0x790ff0; public Source SDK util_shared.h

void SceneNode_SetAbsOrigin(CGameSceneNode* pNode, const Vector& vecOrigin); // src: server.dll:0x759bd0 guess: name (the scene node's half of SetAbsOrigin)

// src: as in CTriggerPush::StartTouch (server.dll:0x979dd0)
inline bool IsSolid(const CCollisionProperty* pProp) {
    return (pProp->m_collisionAttribute.m_nCollisionFunctionMask & 3) != 0 && pProp->m_nSolidType != 0;
}

inline void Physics_TraceEntity(CBaseEntity* pBaseEntity, const Vector& vecAbsStart, const Vector& vecAbsEnd, uint64_t mask, CGameTrace* ptr) {
    if (pBaseEntity->GetDamageType() != DMG_GENERIC) {
        g_pGameRules->WeaponTraceEntity(pBaseEntity, vecAbsStart, vecAbsEnd, mask, ptr);
    } else {
        UTIL_TraceEntity(pBaseEntity, vecAbsStart, vecAbsEnd, mask, ptr);
    }
}

inline void PhysicsCheckSweep(CBaseEntity* pEntity, const Vector& vecAbsStart, const Vector& vecAbsDelta, CGameTrace* pTrace) {
    uint64_t mask = pEntity->PhysicsSolidMaskForEntity();
    Vector vecAbsEnd;
    vecAbsEnd.x = vecAbsStart.x + vecAbsDelta.x;
    vecAbsEnd.y = vecAbsStart.y + vecAbsDelta.y;
    vecAbsEnd.z = vecAbsStart.z + vecAbsDelta.z;

    // Set collision type
    if (!pEntity->GetCollisionProp() || !IsSolid(pEntity->GetCollisionProp())) {
        // don't collide with monsters
        mask &= ~CONTENTS_MONSTER;
    }
    Physics_TraceEntity(pEntity, vecAbsStart, vecAbsEnd, mask, pTrace);
}

// server.dll:0x8b8350 (346 B)
void CBaseEntity::PhysicsPushEntity(const Vector& push, CGameTrace* pTrace) {
    // NOTE: absorigin and origin must be equal because there is no moveparent
    Vector prevOrigin;
    prevOrigin = m_pGameSceneNode->GetAbsOrigin();
    PhysicsCheckSweep(this, prevOrigin, push, pTrace);

    if (pTrace->m_flFraction)
        SceneNode_SetAbsOrigin(m_pGameSceneNode, pTrace->m_vEndPos);

    if (pTrace->m_pEnt)
        PhysicsImpact(static_cast<CBaseEntity*>(pTrace->m_pEnt), *pTrace);
}
