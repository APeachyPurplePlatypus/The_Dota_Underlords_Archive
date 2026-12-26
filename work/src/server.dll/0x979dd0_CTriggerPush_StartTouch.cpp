// src: RTTI .?AVCTriggerPush@@ slot 117; schema CTriggerPush; Source SDK game/server/triggers.cpp CTriggerPush::Touch
//      (this build pushes once when the touch starts).
#include "source2/server_trigger_push.h"
#include "source2/mathlib_vecmat.h"
#include "source2/mathlib/vector_inlines.h"

void Server_BaseTriggerStartTouch(CBaseTrigger* pSelf, CBaseEntity* pOther);  // src: server.dll:0x9700d0
void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                  // src: server.dll:0x0b49a0
void Server_ApplyAbsVelocityImpulse(CBaseEntity* pSelf, const Vector& vecImpulse); // src: server.dll:0x3acfc0 (Source SDK CBaseEntity::ApplyAbsVelocityImpulse)
void Server_SetGroundEntity(CBaseEntity* pSelf, CBaseEntity* pGround);         // src: server.dll:0x8bb600 (Source SDK CBaseEntity::SetGroundEntity)

enum { MOVETYPE_NONE = 0, MOVETYPE_PUSH = 7 }; // public Source SDK const.h

// guess: the collision function mask replaces the SDK's FSOLID_NOT_SOLID test
inline bool IsSolid(const CCollisionProperty* pProp) {
    return (pProp->m_collisionAttribute.m_nCollisionFunctionMask & 3) != 0 && pProp->m_nSolidType != 0;
}
inline bool IsSolid(CBaseEntity* pEntity) {
    return pEntity->GetCollisionProp() && IsSolid(pEntity->GetCollisionProp());
}
inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

// server.dll:0x979dd0 (305 B)
void CTriggerPush::StartTouch(CBaseEntity* pOther) {
    Server_BaseTriggerStartTouch(this, pOther);

    if (!IsSolid(pOther) || pOther->m_MoveType == MOVETYPE_PUSH || pOther->m_MoveType == MOVETYPE_NONE)
        return;
    if (!PassesTriggerFilters(pOther))
        return;
    if (GetMoveParent(pOther))
        return;

    if (m_bTriggerOnStartTouch) {
        Vector vecAbsDir;
        VectorRotate(&m_vecPushDir, EntityToWorldTransform(this), &vecAbsDir);

        Server_ApplyAbsVelocityImpulse(pOther, m_flPushSpeed * vecAbsDir);
        if (vecAbsDir.z > 0)
            Server_SetGroundEntity(pOther, nullptr);
    }
}
