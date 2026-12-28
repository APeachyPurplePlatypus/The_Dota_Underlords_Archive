#pragma once
// The steps that the three physics initializers of the collision property share: server.dll:0x803d60 (box of its own), 0x804110
// (oriented box) and 0x8044c0 (model).
// src: public Source SDK game/shared/physics_main_shared.cpp / baseentity_shared.cpp CBaseEntity::VPhysicsInitNormal and
// VPhysicsInitStatic, moved to the collision property; public SDK solid types. Include with GAME_DLL defined.
#include "server_disable_motion.h"
#include "server_entity_component.h"
#include "server_collision_attribute_change.h"
#include "model_state_physics.h"
#include "server_entity_motion.h"
#include "networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_nSolidType)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_CollisionGroup)

void CollisionProp_MarkPartitionHandleDirty(CCollisionProperty* pCollision);  // server.dll:0x8066f0
void CollisionProp_UpdateServerPartitionMask(CCollisionProperty* pCollision); // server.dll:0x806810
// guess: name. Builds the physics of the entity's model
class IPhysAggregateInstance* BodyComponent_SetupPhysics(CBodyComponentServer* pBodyComponent, CBaseEntity* pEntity); // server.dll:0x803be0

enum { MOVETYPE_VPHYSICS = 6, MOVETYPE_PUSH = 7, MOVECOLLIDE_DEFAULT = 0 };
enum { EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14 };
enum { MOTION_TYPE_DYNAMIC = 1, MOTION_TYPE_STATIC = 2, MOTION_TYPE_KEYFRAMED = 3 }; // guess: names

inline CBaseEntity* GetOuter(const CCollisionProperty* pCollision) { return static_cast<CBaseEntity*>(pCollision->m_pOuter); }

inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

inline void MarkSurroundingBoundsDirty(CCollisionProperty* pCollision) {
    if (GetOuter(pCollision)->IsWorld())
        return;
    GetOuter(pCollision)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    CollisionProp_MarkPartitionHandleDirty(pCollision);
    GetOuter(pCollision)->m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60;
}

// The part of SetSolid (0x8056a0) that remains for a solid type other than SOLID_BSP
inline void SetSolid(CCollisionProperty* pProp, int8_t nSolid) {
    if (pProp->m_nSolidType == nSolid)
        return;
    MarkSurroundingBoundsDirty(pProp);
    SetNetworkVar<CCollisionProperty_NetworkVar_m_nSolidType>(pProp->m_nSolidType, nSolid);
    CollisionRulesChanged(GetOuter(pProp));
    CollisionProp_UpdateServerPartitionMask(pProp);
}

inline void SetIdealMotionType(CBodyComponentServer* pBodyComponent, int nMotionType) { // guess: name
    for (int i = 0; i < pBodyComponent->m_vecSceneNodes.Count(); i++) {
        if (CSkeletonMotionNode* pSkeleton = static_cast<CSkeletonMotionNode*>(pBodyComponent->m_vecSceneNodes[i]->GetSkeletonForAnim()))
            pSkeleton->m_modelState.SetIdealMotionType(nMotionType);
    }
}

inline void SetCollisionGroup(CCollisionProperty* pProp, int nCollisionGroup) {
    if (static_cast<int>(pProp->m_CollisionGroup) != nCollisionGroup) {
        SetNetworkVar<CCollisionProperty_NetworkVar_m_CollisionGroup>(pProp->m_CollisionGroup, static_cast<uint8_t>(nCollisionGroup));
        CCollisionAttributeChange change(pProp);
        CollisionAttribute_SetGroup(change.Attribute(), pProp->m_CollisionGroup);
        CollisionRulesChanged(GetOuter(pProp));
    }
}

inline void AddSolidMaskOfEntity(CCollisionProperty* pProp) { // guess: name
    CCollisionAttributeChange change(pProp);
    change.Attribute().m_nInteractsWith.m_Value |= GetOuter(pProp)->PhysicsSolidMaskForEntity();
}

// guess: name. src: server.dll:0x803d60; the motion type is not read. The Linux build passes it: 3 at 0x1020b5a, call of 0xfddc20.
IPhysAggregateInstance* CollisionProp_VPhysicsInitBBox(
    CCollisionProperty* pProp, int nMotionType, int nCollisionGroup, const Vector& vecMins, const Vector& vecMaxs);
