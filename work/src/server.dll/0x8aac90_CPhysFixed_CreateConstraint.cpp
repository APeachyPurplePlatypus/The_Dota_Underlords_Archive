// src: RTTI (.?AVCPhysFixed@@ in server.dll, primary vtable slot 212 -> 0x8aac90);
//      schema (work/schemas/server.dll.json: CPhysFixed 0x4b0, base CPhysConstraint 0x498);
//      str ("phys_use_block_solver" @ server.dll:0x12882c8, dyninit 0x787b0);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysFixed::CreateConstraint;
//      callees server.dll:0x3f7e90 (FindWorld), 0xb8e9b0 (SetIdentityMatrix),
//              0xbcf070 (ComputeRelativeTransform), 0x0b49a0 (CGameSceneNode::UpdateWorldSpace),
//              0xb88c70 (AngleQuaternion), 0x89e260 (PhysWeldJointDesc_t::SetOrientation).
#include "source2/server_phys_hinge.h"
#include "source2/physics_object_body.h"
#include "source2/phys_revolute_joint.h"

#define SF_CONSTRAINT_START_INACTIVE 0x0004 // public Source SDK game/server/physconstraint.cpp
#define FVPHYSICS_CONSTRAINT_STATIC  0x0002 // public Source SDK vphysics_interface.h
#define WORLD_ENTITY_HANDLE          0x8000u

extern ConVar phys_use_block_solver; // src: server.dll:0x12882c8 ("phys_use_block_solver")

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
void SetIdentityMatrix(matrix3x4_t& matrix);                  // src: server.dll:0xb8e9b0
void ComputeRelativeTransform(const IPhysicsObjectBody* pRef, const IPhysicsObjectBody* pAttached,
                              matrix3x4_t& attachedRefXform); // src: server.dll:0xbcf070

// src: public Source SDK vphysics/constraints.h constraint_breakableparams_t::Defaults
inline void ConstraintBreakableDefaults(constraint_breakableparams_t& params) {
    params.forceLimit = 0.0f;
    params.torqueLimit = 0.0f;
    params.strength = 1.0f;
    params.bodyMassScale[0] = 1.0f;
    params.bodyMassScale[1] = 1.0f;
    params.isActive = true;
}

// src: public Source SDK vphysics/constraints.h constraint_fixedparams_t
struct constraint_fixedparams_t {
    inline void Defaults() {
        SetIdentityMatrix(attachedRefXform);
        ConstraintBreakableDefaults(constraint);
    }

    inline void InitWithCurrentObjectState(IPhysicsObjectBody* pRef, IPhysicsObjectBody* pAttached) {
        ComputeRelativeTransform(pRef, pAttached, attachedRefXform);
    }

    matrix3x4_t attachedRefXform;            // +0x00
    constraint_breakableparams_t constraint; // +0x30
};
static_assert(offsetof(constraint_fixedparams_t, constraint) == 0x30, "constraint_fixedparams_t::constraint");
static_assert(sizeof(constraint_fixedparams_t) == 0x48, "constraint_fixedparams_t size");

// src: server.dll:0x8aadb8..0x8aaf57; Rubikon weld/fixed joint descriptor (type 6, 0x90 B)
// guess: struct and member names
struct PhysWeldJointDesc_t {
    enum { TYPE_WELD = 6 };

    PhysWeldJointDesc_t(IPhysicsObjectBody* pBody0, IPhysicsObjectBody* pBody1)
        : m_nType(TYPE_WELD), m_pBodies{ pBody0, pBody1 }, m_bEnableCollision(true), m_bUnknown51(false),
          m_flFriction(0.0f), m_flUnknown58(0.0f), m_flUnknown5C(0.0f), m_pUserData0(nullptr), m_pUserData1(nullptr),
          m_bUseBlockSolver(false), m_flLinearFrequency(0.0f), m_flLinearDampingRatio(0.0f),
          m_flLinearMaxImpulse(0.0f), m_flAngularFrequency(0.0f), m_flAngularDampingRatio(0.0f),
          m_flAngularMaxImpulse(0.0f) {
    }

    void SetOrientation(const Quaternion& qRotation); // src: server.dll:0x89e260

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
    float m_flLinearFrequency;        // +0x74
    float m_flLinearDampingRatio;     // +0x78
    float m_flLinearMaxImpulse;       // +0x7c
    float m_flAngularFrequency;       // +0x80
    float m_flAngularDampingRatio;    // +0x84
    float m_flAngularMaxImpulse;      // +0x88
};
static_assert(offsetof(PhysWeldJointDesc_t, m_bEnableCollision) == 0x50, "m_bEnableCollision");
static_assert(offsetof(PhysWeldJointDesc_t, m_bUseBlockSolver) == 0x70, "m_bUseBlockSolver");
static_assert(offsetof(PhysWeldJointDesc_t, m_flAngularFrequency) == 0x80, "m_flAngularFrequency");
static_assert(sizeof(PhysWeldJointDesc_t) == 0x90, "PhysWeldJointDesc_t size");

// ---- CPhysFixed (schema server.dll.json: sizeof 0x4b0, base CPhysConstraint 0x498) ----
class CPhysFixed : public CPhysConstraint {
public:
    IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info) override; // slot 212, server.dll:0x8aac90 (914 B)

    float m_flLinearFrequency;       // +0x498
    float m_flLinearDampingRatio;    // +0x49c
    float m_flAngularFrequency;      // +0x4a0
    float m_flAngularDampingRatio;   // +0x4a4
    bool m_bEnableLinearConstraint;  // +0x4a8
    bool m_bEnableAngularConstraint; // +0x4a9
};
static_assert(offsetof(CPhysFixed, m_flLinearFrequency) == 0x498, "CPhysFixed::m_flLinearFrequency");
static_assert(offsetof(CPhysFixed, m_bEnableLinearConstraint) == 0x4a8, "CPhysFixed::m_bEnableLinearConstraint");
static_assert(offsetof(CPhysFixed, m_bEnableAngularConstraint) == 0x4a9, "CPhysFixed::m_bEnableAngularConstraint");
static_assert(sizeof(CPhysFixed) == 0x4b0, "CPhysFixed size");

// server.dll:0x8aac90 (914 B, 5 chunks: 0x8aac90, 0x8aad7f, 0x8aadb8, 0x8aaf70, 0x8aafff)
IPhysConstraintHandle* CPhysFixed::CreateConstraint(const hl_constraint_info_t& info) {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysConstraintWorld* pWorld = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup)->m_pWorld;
    if (!pWorld) {
        return nullptr;
    }

    constraint_fixedparams_t fixed;
    fixed.Defaults();
    fixed.InitWithCurrentObjectState(info.pObjects[0], info.pObjects[1]);
    ConstraintBreakableDefaults(fixed.constraint);
    fixed.constraint.forceLimit = m_forceLimit;
    fixed.constraint.torqueLimit = m_torqueLimit;
    fixed.constraint.isActive = !(m_spawnflags & SF_CONSTRAINT_START_INACTIVE);
    fixed.constraint.bodyMassScale[0] = info.massScale[0];
    fixed.constraint.bodyMassScale[1] = info.massScale[1];

    if (info.pObjects[0]->GetEntityHandle() == WORLD_ENTITY_HANDLE) {
        IPhysicsObjectBody* pAttached = info.pObjects[1];
        if (pAttached) {
            uint16_t flags = static_cast<uint16_t>(pAttached->GetGameFlags() | FVPHYSICS_CONSTRAINT_STATIC);
            pAttached->SetGameFlags(flags);
        }
    }

    PhysWeldJointDesc_t desc(info.pObjects[0], info.pObjects[1]);
    CGameSceneNode* pSceneNode = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode);
    desc.m_Frames[0].m_vecOrigin = desc.m_pBodies[0]->WorldToLocalPoint(pSceneNode->m_vecAbsOrigin);
    desc.m_Frames[1].m_vecOrigin = desc.m_pBodies[1]->WorldToLocalPoint(pSceneNode->m_vecAbsOrigin);

    CGameSceneNode* pSceneNode2 = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode2);
    Quaternion qAngles(RadianEuler(pSceneNode2->m_angAbsRotation));
    desc.SetOrientation(qAngles);

    desc.m_bUseBlockSolver = phys_use_block_solver.GetBool();
    desc.m_flLinearFrequency = m_flLinearFrequency;
    desc.m_flLinearDampingRatio = m_flLinearDampingRatio;
    desc.m_flAngularFrequency = m_flAngularFrequency;
    desc.m_flAngularDampingRatio = m_flAngularDampingRatio;

    IPhysConstraintHandle* pConstraint = pWorld->AddWeldJoint(desc);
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
