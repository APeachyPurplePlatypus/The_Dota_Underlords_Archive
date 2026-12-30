#pragma once
// The physics object of an entity, as the server code expands VPhysicsGetObject at each use (server.dll:0x3aca60, 0x3acfc0,
// 0x7c53e0): the first body of the aggregate that the model state holds.
// guess: interface and method names; slots by their use.
#include "server_entities.h"
#include "physics_object_body.h"

// src: public Source SDK ivp gamevcollisionevent_t (vcollisionevent_t: pObjects first, collisionSpeed; pEntities last)
struct gamevcollisionevent_t {
    IPhysicsObjectBody* pObjects[2]; // +0x00: the other object is pObjects[!index] (0x8d1345)
    int surfaceProps[2];             // +0x10 (0x7d72ed)
    bool isCollision;                // +0x18
    bool isShadowCollision;          // +0x19
    float deltaCollisionTime;        // +0x1c (0x7d72a2)
    float collisionSpeed;            // +0x20
    uint8_t m_Opaque24[0x1c];        // +0x24 // RULE-EXCEPTION: filler-member, not in the public struct and no reader found
    class IPhysicsCollisionData* pInternalData; // +0x40 (0x842c93)
    Vector preVelocity[2];           // +0x48
    Vector postVelocity[2];          // +0x60 (0x842cb9)
    Vector preAngularVelocity[2];    // +0x78
    CBaseEntity* pEntities[2];       // +0x90
};
static_assert(offsetof(gamevcollisionevent_t, collisionSpeed) == 0x20, "collisionSpeed");
static_assert(offsetof(gamevcollisionevent_t, pEntities) == 0x90, "pEntities");

class IPhysicsObjectAggregate {
public:
    virtual void AggregateSlot0(); virtual void AggregateSlot1(); virtual void AggregateSlot2(); virtual void AggregateSlot3(); virtual void AggregateSlot4(); virtual void AggregateSlot5(); virtual void AggregateSlot6(); virtual void AggregateSlot7();
    virtual void AggregateSlot8(); virtual void AggregateSlot9(); virtual void AggregateSlot10(); virtual void AggregateSlot11();
    virtual int GetBodyCount();                     // slot 12 (+0x60)
    virtual void AggregateSlot13();
    virtual IPhysicsObjectBody* GetBody(int nBody); // slot 14 (+0x70)
    virtual void AggregateSlot15(); virtual void AggregateSlot16(); virtual void AggregateSlot17(); virtual void AggregateSlot18(); virtual void AggregateSlot19(); virtual void AggregateSlot20(); virtual void AggregateSlot21();
    virtual void AggregateSlot22(); virtual void AggregateSlot23(); virtual void AggregateSlot24(); virtual void AggregateSlot25(); virtual void AggregateSlot26(); virtual void AggregateSlot27(); virtual void AggregateSlot28();
    virtual void AggregateSlot29(); virtual void AggregateSlot30(); virtual void AggregateSlot31(); virtual void AggregateSlot32(); virtual void AggregateSlot33(); virtual void AggregateSlot34();
    virtual void Wake(); // slot 35 (+0x118), server.dll:0x8d5c03; guess: name (wakes aggregate bodies)
    virtual void AggregateSlot36(); virtual void AggregateSlot37(); virtual void AggregateSlot38(); virtual void AggregateSlot39(); virtual void AggregateSlot40(); virtual void AggregateSlot41(); virtual void AggregateSlot42();
    virtual void AggregateSlot43(); virtual void AggregateSlot44(); virtual void AggregateSlot45(); virtual void AggregateSlot46(); virtual void AggregateSlot47(); virtual void AggregateSlot48(); virtual void AggregateSlot49();
    virtual void AggregateSlot50(); virtual void AggregateSlot51(); virtual void AggregateSlot52(); virtual void AggregateSlot53(); virtual void AggregateSlot54(); virtual void AggregateSlot55();
    virtual float GetMass();                        // slot 56 (+0x1c0), 0x8d0788
    virtual void SetMass(float flMass);             // slot 57 (+0x1c8), 0x8d079c
};

inline IPhysicsObjectAggregate* EntityPhysicsObjectAggregate(const CBaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent)
        return nullptr;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<IPhysicsObjectAggregate*>(pSkeleton->m_modelState.m_pVPhysicsAggregate) : nullptr;
}

// src: public Source SDK CBaseEntity::VPhysicsGetObject
inline IPhysicsObjectBody* VPhysicsGetObject(const CBaseEntity* pEntity) {
    IPhysicsObjectAggregate* pAggregate = EntityPhysicsObjectAggregate(pEntity);
    if (pAggregate && pAggregate->GetBodyCount() > 0)
        return pAggregate->GetBody(0);
    return nullptr;
}
