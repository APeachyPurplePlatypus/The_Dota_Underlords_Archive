// src: RTTI (.?AVCPhysSlideConstraint@@ in server.dll, primary vtable slot 212 -> 0x8a99d0);
//      schema (work/schemas/server.dll.json: CPhysSlideConstraint 0x550, base CPhysConstraint 0x498);
//      str ("phys_use_block_solver" @ server.dll:0x12882c8, dyninit 0x787b0);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysSlideConstraint::CreateConstraint;
//      callees server.dll:0x3f7e90 (FindWorld), 0xb8e9b0 (SetIdentityMatrix),
//              0x0b49a0 (CGameSceneNode::UpdateWorldSpace), 0xb8f280 (VectorNormalize),
//              0xbcf120 (constraint_slidingparams_t::InitWithCurrentObjectState),
//              0x6e3fb0 (PhysPrismaticJointDesc_t::SetAxis).
#include <math.h>

#include "source2/server_phys_slide_constraint.h"
#include "source2/physics_object_body.h"
#include "source2/phys_revolute_joint.h"
#include "source2/mathlib_vector_inlines.h"

#define SF_SLIDE_LIMIT_ENDS          0x0002 // public Source SDK game/server/physconstraint.cpp
#define SF_CONSTRAINT_START_INACTIVE 0x0004 // public Source SDK game/server/physconstraint.cpp

extern ConVar phys_use_block_solver; // src: server.dll:0x12882c8 ("phys_use_block_solver")

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
void SetIdentityMatrix(matrix3x4_t& matrix);                  // src: server.dll:0xb8e9b0

// src: public Source SDK vphysics/constraints.h constraint_breakableparams_t::Defaults
inline void ConstraintBreakableDefaults(constraint_breakableparams_t& params) {
    params.forceLimit = 0.0f;
    params.torqueLimit = 0.0f;
    params.strength = 1.0f;
    params.bodyMassScale[0] = 1.0f;
    params.bodyMassScale[1] = 1.0f;
    params.isActive = true;
}

// src: public Source SDK vphysics/constraints.h constraint_slidingparams_t
struct constraint_slidingparams_t {
    inline void Defaults() {
        SetIdentityMatrix(attachedRefXform);
        slideAxisRef.x = 0.0f;
        slideAxisRef.y = 0.0f;
        slideAxisRef.z = 0.0f;
        limitMin = 0.0f;
        limitMax = 0.0f;
        friction = 0.0f;
        velocity = 0.0f;
        ConstraintBreakableDefaults(constraint);
    }

    void InitWithCurrentObjectState(IPhysicsObjectBody* pRef, IPhysicsObjectBody* pAttached,
                                    const Vector& slideDirWorldspace); // src: server.dll:0xbcf120

    matrix3x4_t attachedRefXform;            // +0x00
    Vector slideAxisRef;                     // +0x30
    constraint_breakableparams_t constraint; // +0x3c
    float limitMin;                          // +0x54
    float limitMax;                          // +0x58
    float friction;                          // +0x5c
    float velocity;                          // +0x60
};
static_assert(offsetof(constraint_slidingparams_t, constraint) == 0x3c, "constraint_slidingparams_t::constraint");
static_assert(offsetof(constraint_slidingparams_t, limitMin) == 0x54, "constraint_slidingparams_t::limitMin");
static_assert(sizeof(constraint_slidingparams_t) == 0x64, "constraint_slidingparams_t size");

// src: server.dll:0x8a9cc9..0x8a9e01; Rubikon prismatic/slide joint descriptor (type 2, 0x98 B)
// guess: struct and member names
struct PhysPrismaticJointDesc_t {
    enum { TYPE_PRISMATIC = 2 };

    PhysPrismaticJointDesc_t(IPhysicsObjectBody* pBody0, IPhysicsObjectBody* pBody1)
        : m_nType(TYPE_PRISMATIC), m_pBodies{ pBody0, pBody1 }, m_bEnableCollision(true), m_bUnknown51(false),
          m_flFriction(0.0f), m_flUnknown58(0.0f), m_flUnknown5C(0.0f), m_pUserData0(nullptr), m_pUserData1(nullptr),
          m_bUseBlockSolver(false), m_nMotorMode(PHYS_MOTOR_OFF), m_flMotorTargetOffset(0.0f),
          m_flMotorFrequency(0.0f), m_flMotorDampingRatio(0.0f), m_flMotorTargetVelocity(0.0f),
          m_flMotorMaxForce(0.0f), m_bEnableLimit(false), m_flMinLimit(0.0f), m_flMaxLimit(0.0f) {
    }

    void SetAxis(const Vector& vecAxis); // src: server.dll:0x6e3fb0

    int32_t m_nType;                  // +0x00
    IPhysicsObjectBody* m_pBodies[2]; // +0x08
    PhysJointFrame_t m_Frames[2];     // +0x18
    bool m_bEnableCollision;          // +0x50
    bool m_bUnknown51;                // +0x51
    float m_flFriction;               // +0x54
    float m_flUnknown58;              // +0x58
    float m_flUnknown5C;              // +0x5c
    void* m_pUserData0;               // +0x60
    void* m_pUserData1;               // +0x68
    bool m_bUseBlockSolver;           // +0x70
    PhysMotorMode_t m_nMotorMode;     // +0x74
    float m_flMotorTargetOffset;      // +0x78
    float m_flMotorFrequency;         // +0x7c
    float m_flMotorDampingRatio;      // +0x80
    float m_flMotorTargetVelocity;    // +0x84
    float m_flMotorMaxForce;          // +0x88
    bool m_bEnableLimit;              // +0x8c
    float m_flMinLimit;               // +0x90
    float m_flMaxLimit;               // +0x94
};
static_assert(offsetof(PhysPrismaticJointDesc_t, m_bEnableCollision) == 0x50, "m_bEnableCollision");
static_assert(offsetof(PhysPrismaticJointDesc_t, m_bUseBlockSolver) == 0x70, "m_bUseBlockSolver");
static_assert(offsetof(PhysPrismaticJointDesc_t, m_bEnableLimit) == 0x8c, "m_bEnableLimit");
static_assert(sizeof(PhysPrismaticJointDesc_t) == 0x98, "PhysPrismaticJointDesc_t size");

// server.dll:0x8a99d0 (1322 B)
IPhysConstraintHandle* CPhysSlideConstraint::CreateConstraint(const hl_constraint_info_t& info) {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysConstraintWorld* pWorld = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup)->m_pWorld;
    if (!pWorld) {
        return nullptr;
    }

    constraint_slidingparams_t slide;
    slide.Defaults();
    slide.constraint.forceLimit = m_forceLimit;
    slide.constraint.torqueLimit = m_torqueLimit;
    slide.constraint.isActive = !(m_spawnflags & SF_CONSTRAINT_START_INACTIVE);
    slide.constraint.bodyMassScale[0] = info.massScale[0];
    slide.constraint.bodyMassScale[1] = info.massScale[1];

    CGameSceneNode* pSceneNode = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode);
    Vector axis = m_axisEnd - pSceneNode->m_vecAbsOrigin;
    VectorNormalize(axis);
    for (int i = 0; i < 3; i++) {
        if (fabsf(axis[i]) > 0.998f) {
            if (axis[i] < 0.0f) {
                axis[i] = -1.0f;
            } else {
                axis[i] = 1.0f;
            }
            axis[(i + 1) % 3] = 0.0f;
            axis[(i + 2) % 3] = 0.0f;
            break;
        }
    }

    slide.InitWithCurrentObjectState(info.pObjects[0], info.pObjects[1], axis);
    slide.friction = m_slideFriction;

    if (m_spawnflags & SF_SLIDE_LIMIT_ENDS) {
        CGameSceneNode* pSceneNode2 = m_pGameSceneNode;
        Server_SceneNodeUpdateWorldSpace(pSceneNode2);

        slide.limitMin = DotProduct(axis, pSceneNode2->m_vecAbsOrigin);
        slide.limitMax = DotProduct(axis, m_axisEnd);
        if (slide.limitMax < slide.limitMin) {
            V_swap(slide.limitMin, slide.limitMax);
        }

        Vector pos = info.pObjects[1]->GetPosition();
        float offset = DotProduct(pos.Base(), axis.Base());
        if (offset < slide.limitMin) {
            slide.limitMin = offset;
        } else if (offset > slide.limitMax) {
            slide.limitMax = offset;
        }
        slide.limitMin -= offset;
        slide.limitMax -= offset;
    }

    IPhysConstraintHandle* pConstraint;
    if (m_bUseEntityPivot) {
        PhysPrismaticJointDesc_t desc(info.pObjects[0], info.pObjects[1]);
        CGameSceneNode* pSceneNode3 = m_pGameSceneNode;
        Server_SceneNodeUpdateWorldSpace(pSceneNode3);
        desc.m_Frames[0].m_vecOrigin = desc.m_pBodies[0]->WorldToLocalPoint(pSceneNode3->m_vecAbsOrigin);
        desc.m_Frames[1].m_vecOrigin = desc.m_pBodies[1]->WorldToLocalPoint(pSceneNode3->m_vecAbsOrigin);
        desc.SetAxis(axis);
        desc.m_bUseBlockSolver = true;
        if (slide.limitMin != slide.limitMax) {
            desc.m_bEnableLimit = true;
            desc.m_flMinLimit = slide.limitMin;
            desc.m_flMaxLimit = slide.limitMax;
        }
        desc.m_flFriction = (slide.friction < 0.0f) ? 0.0f : slide.friction;
        pConstraint = pWorld->AddPrismaticJoint(desc);
    } else {
        pConstraint = pWorld->CreateSlidingConstraint(info.pObjects[0], info.pObjects[1], slide, phys_use_block_solver.GetBool());
    }

    if (!pConstraint) {
        return nullptr;
    }

    if (!m_bEnableLinearConstraint) {
        pConstraint->DisableLinearConstraint();
    }
    if (!m_bEnableAngularConstraint) {
        pConstraint->DisableAngularConstraint();
    }

    float flForceLimit = m_forceLimit;
    float flTorqueLimit = m_torqueLimit;
    if (flForceLimit > 0.0f || flTorqueLimit > 0.0f) {
        pConstraint->SetBreakForce(flForceLimit);
        pConstraint->SetBreakTorque(flTorqueLimit);
        CPhysConstraintNotifyDelegate cb = { this, &CPhysConstraint::OnNotifyForceReached };
        pConstraint->SetNotifyDelegate(cb);
    }

    return pConstraint;
}
