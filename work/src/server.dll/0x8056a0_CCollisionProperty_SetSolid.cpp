// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::SetSolid, MarkSurroundingBoundsDirty.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_nSolidType)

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

// server.dll:0x8056a0 (314 B)
void CollisionProp_SetSolid(CCollisionProperty* pProp, int8_t nSolid) {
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
