// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::SetSolid, MarkSurroundingBoundsDirty (inlined here).
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_nSolidType)
NETWORK_VAR_CHANGER(CCollisionProperty, m_CollisionGroup)

void CollisionProp_MarkPartitionHandleDirty(CCollisionProperty* pCollision);   // server.dll:0x8066f0
void CollisionProp_UpdateServerPartitionMask(CCollisionProperty* pCollision);  // server.dll:0x806810

enum { SOLID_BSP = 1, SOLID_VPHYSICS = 6 };
enum { EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14 };

inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

inline CBaseEntity* GetRootMoveParent(CBaseEntity* pEntity) {
    CBaseEntity* pParent = GetMoveParent(pEntity);
    while (pParent) {
        pEntity = pParent;
        pParent = GetMoveParent(pEntity);
    }
    return pEntity;
}

inline CBaseEntity* GetOuter(const CCollisionProperty* pCollision) { return static_cast<CBaseEntity*>(pCollision->m_pOuter); }

inline int8_t GetSolid(CBaseEntity* pEntity) { return pEntity->GetCollisionProp() ? pEntity->GetCollisionProp()->m_nSolidType : 0; }

inline void MarkSurroundingBoundsDirty(CCollisionProperty* pCollision) {
    if (GetOuter(pCollision)->IsWorld())
        return;
    GetOuter(pCollision)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    CollisionProp_MarkPartitionHandleDirty(pCollision);
    GetOuter(pCollision)->m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60;
}

inline void CollisionProp_SetSolid(CCollisionProperty* pProp, int8_t nSolid) {
    if (pProp->m_nSolidType == nSolid)
        return;

    MarkSurroundingBoundsDirty(pProp);

    // A brush model inside a hierarchy must be SOLID_VPHYSICS, because its parent might rotate.
    if (nSolid == SOLID_BSP && GetMoveParent(GetOuter(pProp)) && GetSolid(GetRootMoveParent(GetOuter(pProp))) != SOLID_BSP)
        nSolid = SOLID_VPHYSICS;

    SetNetworkVar<CCollisionProperty_NetworkVar_m_nSolidType>(pProp->m_nSolidType, nSolid);
    CollisionRulesChanged(GetOuter(pProp));
    CollisionProp_UpdateServerPartitionMask(pProp);
}

enum { SOLID_NONE = 0, COLLISION_GROUP_DEBRIS = 1 };

// server.dll:0x804900 (992 B)
// guess: name; the entity stops touching, blocking and answering traces, and becomes debris
void CollisionProp_DisableCollision(CCollisionProperty* pProp) {
    CollisionProp_SetSolid(pProp, SOLID_NONE);
    {
        CCollisionAttributeChange change(pProp);
        change.Attribute().m_nInteractsWith.m_Value |= GetOuter(pProp)->PhysicsSolidMaskForEntity();
    }
    if (pProp->m_CollisionGroup != COLLISION_GROUP_DEBRIS) {
        SetNetworkVar<CCollisionProperty_NetworkVar_m_CollisionGroup>(pProp->m_CollisionGroup, static_cast<uint8_t>(COLLISION_GROUP_DEBRIS));
        CollisionProp_CollisionGroupChanged(pProp);
    }
    CollisionProp_DisableSolidContact(pProp);
    CollisionProp_DisableTouchEvents(pProp);
    CollisionProp_DisableTraceQuery(pProp);
    CollisionProp_CollisionGroupChanged(pProp);
}
