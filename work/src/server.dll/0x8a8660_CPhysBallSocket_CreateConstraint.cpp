// src: RTTI (.?AVCPhysBallSocket@@ in server.dll, primary vtable slot 212 -> 0x8a8660);
//      schema (work/schemas/server.dll.json: CPhysBallSocket 0x4a0, base CPhysConstraint 0x498, field m_flFriction +0x498);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysBallSocket::CreateConstraint;
//      callees server.dll:0x3f7e90 (FindWorld), 0x0b49a0 (CGameSceneNode::UpdateWorldSpace),
//              0xbcef30 (CPhysBallSocketMotor::CPhysBallSocketMotor).
#include "source2/server_phys_constraint.h"
#include "source2/physics_object_body.h"
#include "source2/phys_revolute_joint.h"
#include "source2/game_physics_query.h"
#include "source2/mathlib_vector_inlines.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

// src: server.dll:0x8a86c1..0x8a87b3; Rubikon spherical/ball-socket joint descriptor (type 1, 0x9c B)
// guess: struct and member names
struct PhysBallSocketJointDesc_t {
    enum { TYPE_BALL_SOCKET = 1 };

    PhysBallSocketJointDesc_t(IPhysicsObjectBody* pBody0, IPhysicsObjectBody* pBody1)
        : m_nType(TYPE_BALL_SOCKET), m_pBodies{ pBody0, pBody1 }, m_bEnableCollision(true), m_bUnknown51(false),
          m_flFriction(0.0f), m_flUnknown58(0.0f), m_flUnknown5C(0.0f), m_pUserData0(nullptr), m_pUserData1(nullptr),
          m_nMotorMode(PHYS_MOTOR_OFF), m_qMotorTargetOrientation(quat_identity),
          m_flMotorFrequency(0.0f), m_flMotorDampingRatio(0.0f),
          m_vMotorTargetVelocity(0.0f, 0.0f, 0.0f), m_flMotorMaxTorque(0.0f) {
    }

    int32_t m_nType;                       // +0x00
    IPhysicsObjectBody* m_pBodies[2];      // +0x08
    PhysJointFrame_t m_Frames[2];          // +0x18
    bool m_bEnableCollision;               // +0x50
    bool m_bUnknown51;                     // +0x51
    float m_flFriction;                    // +0x54
    float m_flUnknown58;                   // +0x58
    float m_flUnknown5C;                   // +0x5c
    void* m_pUserData0;                    // +0x60
    void* m_pUserData1;                    // +0x68
    PhysMotorMode_t m_nMotorMode;          // +0x70
    Quaternion m_qMotorTargetOrientation;  // +0x74
    float m_flMotorFrequency;              // +0x84
    float m_flMotorDampingRatio;           // +0x88
    Vector m_vMotorTargetVelocity;         // +0x8c
    float m_flMotorMaxTorque;              // +0x98
};
static_assert(offsetof(PhysBallSocketJointDesc_t, m_bEnableCollision) == 0x50, "m_bEnableCollision");
static_assert(offsetof(PhysBallSocketJointDesc_t, m_nMotorMode) == 0x70, "m_nMotorMode");
static_assert(offsetof(PhysBallSocketJointDesc_t, m_qMotorTargetOrientation) == 0x74, "m_qMotorTargetOrientation");
static_assert(sizeof(PhysBallSocketJointDesc_t) == 0xa0, "PhysBallSocketJointDesc_t size");

// src: server.dll:0x8a8824..0x8a8983; Rubikon ball-socket motor wrapper constructed by 0xbcef30
// guess: interface and method names
class IPhysBallSocketMotor {
public:
    virtual void GetMotorType();                                       // slot 0 (+0x00)
    virtual void IsMotorEnabled();                                     // slot 1 (+0x08)
    virtual void SetMotorEnabled();                                    // slot 2 (+0x10)
    virtual void GetMotorBodyA();                                      // slot 3 (+0x18)
    virtual void GetMotorBodyB();                                      // slot 4 (+0x20)
    virtual void GetMotorFrameA();                                     // slot 5 (+0x28)
    virtual void GetMotorFrameB();                                     // slot 6 (+0x30)
    virtual void SetMotorMode(PhysMotorMode_t eMode);                  // slot 7 (+0x38)
    virtual PhysMotorMode_t GetMotorMode();                            // slot 8 (+0x40)
    virtual void SetMotorTargetOrientation();                          // slot 9 (+0x48)
    virtual void GetMotorTargetOrientation();                          // slot 10 (+0x50)
    virtual void SetMotorFrequency();                                  // slot 11 (+0x58)
    virtual void GetMotorFrequency();                                  // slot 12 (+0x60)
    virtual void SetMotorDampingRatio();                               // slot 13 (+0x68)
    virtual void GetMotorDampingRatio();                               // slot 14 (+0x70)
    virtual void SetMotorTargetVelocity(const Vector& vecVelocity);    // slot 15 (+0x78)
    virtual void GetMotorTargetVelocity();                             // slot 16 (+0x80)
    virtual void SetMotorMaxTorque(float flMaxTorque);                 // slot 17 (+0x88)
};

struct CPhysBallSocketMotor : public IPhysBallSocketMotor {
    explicit CPhysBallSocketMotor(IPhysConstraintHandle* pConstraint); // src: server.dll:0xbcef30

    IPhysConstraintHandle* m_pConstraint; // +0x08
};
static_assert(sizeof(CPhysBallSocketMotor) == 0x10, "CPhysBallSocketMotor size");

// ---- CPhysBallSocket (schema server.dll.json: sizeof 0x4a0, base CPhysConstraint 0x498) ----
class CPhysBallSocket : public CPhysConstraint {
public:
    IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info) override; // slot 212, server.dll:0x8a8660 (859 B)

    float m_flFriction; // +0x498
};
static_assert(offsetof(CPhysBallSocket, m_flFriction) == 0x498, "CPhysBallSocket::m_flFriction");
static_assert(sizeof(CPhysBallSocket) == 0x4a0, "CPhysBallSocket size");

// server.dll:0x8a8660 (859 B, 3 chunks: 0x8a8660, 0x8a87d0, 0x8a8990)
IPhysConstraintHandle* CPhysBallSocket::CreateConstraint(const hl_constraint_info_t& info) {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysConstraintWorld* pWorld = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup)->m_pWorld;
    if (!pWorld) {
        return nullptr;
    }

    PhysBallSocketJointDesc_t desc(info.pObjects[0], info.pObjects[1]);
    CGameSceneNode* pSceneNode = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode);
    desc.m_Frames[0].m_vecOrigin = desc.m_pBodies[0]->WorldToLocalPoint(pSceneNode->m_vecAbsOrigin);
    desc.m_Frames[1].m_vecOrigin = desc.m_pBodies[1]->WorldToLocalPoint(pSceneNode->m_vecAbsOrigin);
    desc.m_flFriction = m_flFriction;

    IPhysConstraintHandle* pConstraint = pWorld->AddBallSocketJoint(desc);
    if (!pConstraint) {
        return nullptr;
    }

    float flForceLimit = m_forceLimit;
    float flTorqueLimit = m_torqueLimit;
    if (flForceLimit > 0.0f || flTorqueLimit > 0.0f) {
        pConstraint->SetBreakForce(flForceLimit);
        pConstraint->SetBreakTorque(flTorqueLimit);
        CPhysConstraintNotifyDelegate cb = { this, &CPhysConstraint::OnNotifyForceReached };
        pConstraint->SetNotifyDelegate(cb);
    }

    CPhysBallSocketMotor motor(pConstraint);
    IPhysBallSocketMotor* pMotor = &motor;
    if (m_flFriction > 0.0f && pMotor->GetMotorMode() == PHYS_MOTOR_OFF) {
        PhysBodyMassData_t massData = info.pObjects[1]->GetMassData();
        if (massData.m_flMass > 0.0f) {
            float flRadius = sqrtf((massData.m_mInertia[0][0] + massData.m_mInertia[1][1] + massData.m_mInertia[2][2]) / 3.0f / massData.m_flMass);
            float flOffsetLen = (massData.m_vCenterOfMass - desc.m_Frames[1].m_vecOrigin).Length();
            if (flOffsetLen > flRadius) {
                flRadius = flOffsetLen;
            }
            uint32_t nSpawnGroup2 = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
            IPhysConstraintWorld* pWorld2 = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup2)->m_pWorld;
            float flMaxTorque = pWorld2->GetGravity().AsVector().Length() * massData.m_flMass * m_flFriction * flRadius;
            pMotor->SetMotorMode(PHYS_MOTOR_VELOCITY);
            pMotor->SetMotorTargetVelocity(Vector(0.0f, 0.0f, 0.0f));
            pMotor->SetMotorMaxTorque(flMaxTorque);
        }
    }

    return pConstraint;
}
