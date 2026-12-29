// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::CheckTraceHullAttack.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/gamemovement.h"

extern Vector vec3_origin; // src: server.dll:0x12557a0

static inline Vector OBBSizeOf(const CCollisionProperty* pCol) {
    Vector size;
    size.x = pCol->OBBMaxs().x - pCol->OBBMins().x;
    size.y = pCol->OBBMaxs().y - pCol->OBBMins().y;
    size.z = pCol->OBBMaxs().z - pCol->OBBMins().z;
    return size;
}

static inline Vector WorldAlignSize(CBaseEntity* pEntity) {
    if (!pEntity->GetCollisionProp())
        return vec3_origin;
    return OBBSizeOf(pEntity->GetCollisionProp());
}

// server.dll:0x7bc480 (425 B)
CBaseEntity* CBaseCombatCharacter::CheckTraceHullAttack(
    float flDist,
    const Vector& mins,
    const Vector& maxs,
    float flDamage,
    int iDmgType,
    float forceScale,
    bool bDamageAnyNPC,
    CUtlVector<CBaseEntity*>* pHitEntities,
    bool bUnknown) {
    Vector forward;
    AngleVectors(m_pGameSceneNode->GetAbsAngles(), &forward, nullptr, nullptr);
    Vector vStart = m_pGameSceneNode->GetAbsOrigin();

    float flVerticalOffset = WorldAlignSize(this).z * 0.5f;
    if (flVerticalOffset < maxs.z) {
        flVerticalOffset = maxs.z + 1.0f;
    }

    vStart.z += flVerticalOffset;
    Vector vEnd;
    vEnd.x = vStart.x + forward.x * flDist;
    vEnd.y = vStart.y + forward.y * flDist;
    vEnd.z = vStart.z + forward.z * flDist;

    return CheckTraceHullAttack(vStart, vEnd, mins, maxs, flDamage, iDmgType, forceScale, bDamageAnyNPC, pHitEntities, bUnknown);
}
