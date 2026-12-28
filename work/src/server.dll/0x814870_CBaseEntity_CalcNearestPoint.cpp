// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::CalcNearestPoint, for an entity that may have no collision
#define GAME_DLL
#include "source2/server_entity_space.h"

void CalcClosestPointOnAABB(const Vector& mins, const Vector& maxs, const Vector& point, Vector& closestOut);  // src: server.dll:0xb89740; public Source SDK collisionutils.h

// server.dll:0x814870 (367 B). guess: name
void CalcNearestPoint(CBaseEntity* pEntity, const Vector& vecWorldPt, Vector* pVecNearestWorldPt)
{
    if (!pEntity->GetCollisionProp()) {
        *pVecNearestWorldPt = pEntity->m_pGameSceneNode->GetAbsOrigin();
        return;
    }

    const CCollisionProperty* pCollision = pEntity->GetCollisionProp();
    Vector vecLocalPt, vecLocalClosestPt;
    pCollision->WorldToCollisionSpace(vecWorldPt, &vecLocalPt);
    CalcClosestPointOnAABB(pCollision->m_vecMins, pCollision->m_vecMaxs, vecLocalPt, vecLocalClosestPt);
    pCollision->CollisionToWorldSpace(vecLocalClosestPt, pVecNearestWorldPt);
}
