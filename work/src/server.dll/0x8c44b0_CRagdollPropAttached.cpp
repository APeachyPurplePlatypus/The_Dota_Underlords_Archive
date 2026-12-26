// src: RTTI (.?AVCRagdollPropAttached@@ in server.dll:0x8c44b0, 144 B)
//      RTTI base (.?AVCRagdollProp@@, server.dll:0x8c0020)
// Canonical Source 2 CRagdollPropAttached scalar deleting dtor (size 0x9a0).

#include <stddef.h>
#include <stdint.h>

struct EntityIdentity {
    uint8_t m_aHead[0x34]; // +0x00..+0x34 // RULE-EXCEPTION: filler-member, opaque CEntityIdentity prefix
    uint32_t m_nWorld;     // +0x34
};

class IPhysicsEnvironment {
public:
    virtual void Slot(int);
    void ReleaseJoint(void* pJoint) {
        typedef void (*ReleaseJointFn)(IPhysicsEnvironment*, void*);
        void** vtbl = *reinterpret_cast<void***>(this);
        reinterpret_cast<ReleaseJointFn>(vtbl[0x3a0 / 8])(this, pJoint);
    }
};

struct PhysicsWorldContainer {
    void* m_pPad00;              // +0x00
    IPhysicsEnvironment* m_pEnv; // +0x08
};

class CPhysicsSystem {
public:
    PhysicsWorldContainer* GetWorld(uint32_t nIndex, uint32_t nWorld); // src: server.dll:0x3f7e90
};
extern CPhysicsSystem* g_pPhysicsSystem; // src: server.dll:0x125e688

class CDefaultPlayerPickupVPhysics {
public:
    virtual void Placeholder() {}
};

class CRagdollProp {
public:
    virtual ~CRagdollProp(); // src: server.dll:0x8c0020
    uint8_t m_aPad08[0x08];    // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque CEntityInstance prefix
    EntityIdentity* m_pEntity; // +0x10
    uint8_t m_aPad18[0x08];    // +0x18..+0x20 // RULE-EXCEPTION: filler-member, opaque CEntityInstance fields
    uint32_t m_nWorldIndex;    // +0x20
    uint8_t m_aRest[0x77c];    // +0x24..+0x7a0 // RULE-EXCEPTION: filler-member, opaque CRagdollProp fields
};

class CRagdollPropAttached : public CRagdollProp, public CDefaultPlayerPickupVPhysics {
public:
    uint8_t m_aMid[0x1e0]; // +0x7a8..+0x988 // RULE-EXCEPTION: filler-member, opaque CRagdollPropAttached fields
    void* m_pJoint;        // +0x988
    uint8_t m_aTail[0x10]; // +0x990..+0x9a0 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CRagdollPropAttached();
    ~CRagdollPropAttached() override {
        uint32_t nWorld = m_pEntity ? m_pEntity->m_nWorld : 0;
        PhysicsWorldContainer* pWorld = g_pPhysicsSystem->GetWorld(m_nWorldIndex, nWorld);
        pWorld->m_pEnv->ReleaseJoint(m_pJoint);
        m_pJoint = nullptr;
    }
};
static_assert(offsetof(CRagdollPropAttached, m_pJoint) == 0x988, "m_pJoint");
static_assert(sizeof(CRagdollPropAttached) == 0x9a0, "CRagdollPropAttached size");

// Emit implicit scalar deleting dtor (server.dll:0x8c44b0, 144 B)
CRagdollPropAttached::CRagdollPropAttached() {}
