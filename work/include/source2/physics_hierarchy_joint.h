#pragma once
// The constraint that CPhysicsGameSystem holds for a skeleton with a parent (m_mapHierarchyConstraints), with only the slots that are
// used. guess: all names. src: server.dll:0x3fd660, client.dll:0x2be420
#include <stdint.h>

class IPhysicsHierarchyJoint {
public:
    virtual void JointSlot0(); virtual void JointSlot1(); virtual void JointSlot2(); virtual void JointSlot3(); virtual void JointSlot4(); virtual void JointSlot5();
    virtual void JointSlot6(); virtual void JointSlot7(); virtual void JointSlot8(); virtual void JointSlot9(); virtual void JointSlot10(); virtual void JointSlot11();
    virtual void JointSlot12(); virtual void JointSlot13(); virtual void JointSlot14(); virtual void JointSlot15(); virtual void JointSlot16();
    virtual void ReadFrames(); // slot 17 (+0x88)
    virtual void JointSlot18(); virtual void JointSlot19(); virtual void JointSlot20(); virtual void JointSlot21(); virtual void JointSlot22(); virtual void JointSlot23();
    virtual void JointSlot24(); virtual void JointSlot25(); virtual void JointSlot26(); virtual void JointSlot27(); virtual void JointSlot28(); virtual void JointSlot29();
    virtual void JointSlot30(); virtual void JointSlot31(); virtual void JointSlot32(); virtual void JointSlot33(); virtual void JointSlot34(); virtual void JointSlot35();
    virtual void JointSlot36(); virtual void JointSlot37(); virtual void JointSlot38(); virtual void JointSlot39(); virtual void JointSlot40(); virtual void JointSlot41();
    virtual void JointSlot42(); virtual void JointSlot43(); virtual void JointSlot44(); virtual void JointSlot45(); virtual void JointSlot46(); virtual void JointSlot47();
    virtual void JointSlot48(); virtual void JointSlot49(); virtual void JointSlot50();
    virtual void SetEnabled(bool bEnabled); // slot 51 (+0x198)
};

class IPhysicsJointAccess {
public:
    virtual void AccessSlot0();
    virtual void* GetJoint(); // slot 1 (+0x08), null: the joint is gone
    virtual void AccessSlot2(); virtual void AccessSlot3(); virtual void AccessSlot4(); virtual void AccessSlot5(); virtual void AccessSlot6();
    // The spring of the joint, server.dll:0x9218d0. guess: linear and angular, frequency and damping ratio by the values written
    virtual void SetLinearFrequency(float flFrequency);        // slot 7 (+0x38)
    virtual float GetLinearFrequency();                        // slot 8 (+0x40)
    virtual void SetLinearDampingRatio(float flDampingRatio);  // slot 9 (+0x48)
    virtual float GetLinearDampingRatio();                     // slot 10 (+0x50)
    virtual void AccessSlot11(); virtual void AccessSlot12();
    virtual void SetAngularFrequency(float flFrequency);       // slot 13 (+0x68)
    virtual void AccessSlot14();
    virtual void SetAngularDampingRatio(float flDampingRatio); // slot 15 (+0x78)
};

// The physics module makes the object in the buffer
class CPhysicsJointAccess {
public:
    explicit CPhysicsJointAccess(IPhysicsHierarchyJoint* pJoint); // server.dll:0xbcefd0, client.dll:0xbe52c0
    void* GetJoint() { return reinterpret_cast<IPhysicsJointAccess*>(m_Buffer)->GetJoint(); }
    IPhysicsJointAccess* operator->() { return reinterpret_cast<IPhysicsJointAccess*>(m_Buffer); }

private:
    alignas(8) uint8_t m_Buffer[16];
};
static_assert(sizeof(CPhysicsJointAccess) == 0x10, "CPhysicsJointAccess size");
