// src: script description "Body Component Scriptdesc" of CBodyComponent (server.dll:0xa3d37): "AddVelocity" (Add linear and
//      angular velocity to the physics object) and "AddImpulseAtPosition" (Apply an impulse at a worldspace position to the
//      physics). CBodyComponent::m_pSceneNode +0x08 (schema). guess: names of the physics interface methods.
#include "source2/server_entities.h"

class IPhysicsObjectBody {
public:
    virtual void BodySlot0(); virtual void BodySlot1(); virtual void BodySlot2(); virtual void BodySlot3();
    virtual void BodySlot4(); virtual void BodySlot5(); virtual void BodySlot6(); virtual void BodySlot7();
    virtual void BodySlot8(); virtual void BodySlot9(); virtual void BodySlot10(); virtual void BodySlot11();
    virtual void BodySlot12(); virtual void BodySlot13(); virtual void BodySlot14(); virtual void BodySlot15();
    virtual void BodySlot16(); virtual void BodySlot17(); virtual void BodySlot18(); virtual void BodySlot19();
    virtual void BodySlot20(); virtual void BodySlot21(); virtual void BodySlot22(); virtual void BodySlot23();
    virtual void BodySlot24(); virtual void BodySlot25(); virtual void BodySlot26(); virtual void BodySlot27();
    virtual void BodySlot28(); virtual void BodySlot29(); virtual void BodySlot30(); virtual void BodySlot31();
    virtual void BodySlot32(); virtual void BodySlot33(); virtual void BodySlot34(); virtual void BodySlot35();
    virtual void BodySlot36(); virtual void BodySlot37(); virtual void BodySlot38(); virtual void BodySlot39();
    virtual void BodySlot40(); virtual void BodySlot41(); virtual void BodySlot42(); virtual void BodySlot43();
    virtual void BodySlot44(); virtual void BodySlot45(); virtual void BodySlot46(); virtual void BodySlot47();
    virtual void BodySlot48(); virtual void BodySlot49(); virtual void BodySlot50(); virtual void BodySlot51();
    virtual void BodySlot52(); virtual void BodySlot53(); virtual void BodySlot54(); virtual void BodySlot55();
    virtual void BodySlot56(); virtual void BodySlot57(); virtual void BodySlot58(); virtual void BodySlot59();
    virtual void BodySlot60();
    virtual void AddLinearVelocity(const Vector& vecLinearVelocity);   // slot 61 (+0x1e8)
    virtual void BodySlot62(); virtual void BodySlot63(); virtual void BodySlot64(); virtual void BodySlot65();
    virtual void AddAngularVelocity(const Vector& vecAngularVelocity); // slot 66 (+0x210)
    virtual void BodySlot67(); virtual void BodySlot68(); virtual void BodySlot69(); virtual void BodySlot70();
    virtual void BodySlot71(); virtual void BodySlot72();
    virtual void ApplyImpulseAt(const Vector& vecPosition, const Vector& vecImpulse); // slot 73 (+0x248)
};

class IPhysicsObjectAggregate {
public:
    virtual void AggSlot0(); virtual void AggSlot1(); virtual void AggSlot2(); virtual void AggSlot3();
    virtual void AggSlot4(); virtual void AggSlot5(); virtual void AggSlot6(); virtual void AggSlot7();
    virtual void AggSlot8(); virtual void AggSlot9(); virtual void AggSlot10(); virtual void AggSlot11();
    virtual int GetObjectCount();                      // slot 12 (+0x60)
    virtual void AggSlot13();
    virtual IPhysicsObjectBody* GetObject(int nIndex); // slot 14 (+0x70)
};

class CSkeletonPhysicsState {
public:
    uint8_t m_Opaque00[0x250];             // RULE-EXCEPTION: filler-member, skeleton state not used here
    IPhysicsObjectAggregate* m_pAggregate; // +0x250
};
static_assert(offsetof(CSkeletonPhysicsState, m_pAggregate) == 0x250, "skeleton physics aggregate");

class CBodySceneNode {
public:
    virtual void NodeSlot0(); virtual void NodeSlot1(); virtual void NodeSlot2(); virtual void NodeSlot3();
    virtual void NodeSlot4(); virtual void NodeSlot5(); virtual void NodeSlot6(); virtual void NodeSlot7();
    virtual void NodeSlot8();
    virtual CSkeletonPhysicsState* GetSkeletonInstance(); // slot 9 (+0x48)
};

class CBodyComponent {
public:
    virtual ~CBodyComponent();

    void AddVelocity(const Vector& vecLinearVelocity, const Vector& vecAngularVelocity);
    void AddImpulseAtPosition(const Vector& vecPosition, const Vector& vecImpulse);

    CBodySceneNode* m_pSceneNode; // +0x08
};

// server.dll:0x0a5400
void CBodyComponent::AddVelocity(const Vector& vecLinearVelocity, const Vector& vecAngularVelocity) {
    CSkeletonPhysicsState* pSkeleton = m_pSceneNode->GetSkeletonInstance();
    if (!pSkeleton)
        return;

    IPhysicsObjectAggregate* pAggregate = pSkeleton->m_pAggregate;
    if (!pAggregate)
        return;

    int nObjectCount = pAggregate->GetObjectCount();
    for (int i = 0; i < nObjectCount; ++i) {
        IPhysicsObjectBody* pBody = pAggregate->GetObject(i);
        pBody->AddLinearVelocity(vecLinearVelocity);
        pBody->AddAngularVelocity(vecAngularVelocity);
    }
}

// server.dll:0x0a54b0
void CBodyComponent::AddImpulseAtPosition(const Vector& vecPosition, const Vector& vecImpulse) {
    IPhysicsObjectAggregate* pAggregate = m_pSceneNode->GetSkeletonInstance()->m_pAggregate;
    if (!pAggregate)
        return;

    int nObjectCount = pAggregate->GetObjectCount();
    for (int i = 0; i < nObjectCount; ++i)
        pAggregate->GetObject(i)->ApplyImpulseAt(vecPosition, vecImpulse);
}
