#pragma once
// Stopping the physics of a prop, as the shipped code expands it at each use: the model's ideal motion type becomes keyframed,
// the velocities are cleared, and the entity's motion listeners are told.
// src: server.dll:0x8d0e2a..0x8d0ede (CPhysBox), 0x8c74a7..0x8c7558 (CRagdollProp); also open in 0x8d0710, 0x8d5a10, 0x92a100
//      and 0x70df70. The motion type is a networked member: a source defines GAME_DLL before its first include. Member names: data description of CModelState (server.dll:0x784680).
#ifndef GAME_DLL
#error "define GAME_DLL before the first include: networkvar.h picks the server form of CNetworkVar with it"
#endif
#include "source2/networkvar.h"
#include "source2/server_entities.h"
#include "source2/server_step_simulation.h" // GetEntityDataObject

// guess: interface name; slots by their use with the zero vector
class IPhysAggregateMotion {
public:
    virtual void AggSlot0(); virtual void AggSlot1(); virtual void AggSlot2(); virtual void AggSlot3();
    virtual void AggSlot4(); virtual void AggSlot5(); virtual void AggSlot6();
    virtual void SetLinearVelocity(const Vector& vecVelocity);  // slot 7 (+0x38) guess: name
    virtual void AggSlot8();
    virtual void SetAngularVelocity(const Vector& vecVelocity); // slot 9 (+0x48) guess: name
};

// The part of CModelState that holds the physics state. guess: class name (the shipped one is CModelState; other server headers
// have their own views of it).
class CModelStateMotion {
public:
    enum { MOTION_TYPE_DYNAMIC = 1, MOTION_TYPE_STOPPED = 3 }; // guess: name; the value that every shipped use of this code stores

    virtual void ModelStateSlot0();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08)

    void SetIdealMotionType(uint8_t nMotionType);
    void OnIdealMotionTypeChanged(bool bUpdateBodies); // src: server.dll:0x787a10; guess: name

    uint8_t m_Opaque08[0xd8];                   // +0x08..+0xe0 // RULE-EXCEPTION: filler-member, model and cloth state not used here
    IPhysAggregateMotion* m_pVPhysicsAggregate; // +0xe0
    uint8_t m_OpaqueE8[0x142];                  // +0xe8..+0x22a // RULE-EXCEPTION: filler-member, cloth and mesh group state not used here
    typedef CModelStateMotion ThisClass;
    CNetworkVar(uint8_t, m_nIdealMotionType);   // +0x22a
};
static_assert(offsetof(CModelStateMotion, m_pVPhysicsAggregate) == 0xe0, "CModelState::m_pVPhysicsAggregate");
static_assert(offsetof(CModelStateMotion, m_nIdealMotionType) == 0x22a, "CModelState::m_nIdealMotionType");

inline void CModelStateMotion::SetIdealMotionType(uint8_t nMotionType) {
    if (m_nIdealMotionType != nMotionType) {
        m_nIdealMotionType = nMotionType;
        OnIdealMotionTypeChanged(true);
    }
}

class CSkeletonMotionNode : public CGameSceneNode {
public:
    uint64_t m_nSkeletonHierarchyFlags0; // +0x160
    uint64_t m_nSkeletonHierarchyFlags1; // +0x168
    CModelStateMotion m_modelState;      // +0x170
};
static_assert(offsetof(CSkeletonMotionNode, m_modelState) == 0x170, "CSkeletonInstance::m_modelState");

// src: server.dll:0x8b7420 (calls slot 2 of every listener of the data object with the entity and the flag); guess: names
class CMotionListenerList;
void NotifyMotionEnabled(CMotionListenerList* pListeners, CBaseEntity* pEntity, bool bEnabled);
enum { DATAOBJECT_MOTION_LISTENERS = 6 };

inline IPhysAggregateMotion* EntityPhysicsAggregate(CBaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent)
        return nullptr;
    CSkeletonMotionNode* pNode = static_cast<CSkeletonMotionNode*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    return pNode ? pNode->m_modelState.m_pVPhysicsAggregate : nullptr;
}

inline CModelStateMotion* EntityModelState(CBaseEntity* pEntity) {
    return &static_cast<CSkeletonMotionNode*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim())->m_modelState;
}

// guess: name
// The other direction: src server.dll:0x8d0d4a..0x8d0dba (CPhysBox::EnableMotion).
inline void EntityEnableMotion(CBaseEntity* pEntity) {
    EntityModelState(pEntity)->SetIdealMotionType(CModelStateMotion::MOTION_TYPE_DYNAMIC);
    if (void* pListeners = GetEntityDataObject(pEntity->m_pEntity, DATAOBJECT_MOTION_LISTENERS))
        NotifyMotionEnabled(static_cast<CMotionListenerList*>(pListeners), pEntity, true);
}

inline void EntityDisableMotion(CBaseEntity* pEntity) {
    EntityModelState(pEntity)->SetIdealMotionType(CModelStateMotion::MOTION_TYPE_STOPPED);
    if (IPhysAggregateMotion* pAggregate = EntityPhysicsAggregate(pEntity)) {
        pAggregate->SetLinearVelocity(vec3_origin);
        pAggregate->SetAngularVelocity(vec3_origin);
    }
    if (void* pListeners = GetEntityDataObject(pEntity->m_pEntity, DATAOBJECT_MOTION_LISTENERS))
        NotifyMotionEnabled(static_cast<CMotionListenerList*>(pListeners), pEntity, false);
}
