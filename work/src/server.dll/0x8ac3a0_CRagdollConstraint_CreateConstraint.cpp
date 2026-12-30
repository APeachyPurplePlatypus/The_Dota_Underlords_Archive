// src: RTTI (.?AVCRagdollConstraint@@ in server.dll, primary vtable slot 212 -> 0x8ac3a0);
//      schema (work/schemas/server.dll.json: CRagdollConstraint 0x4c0, base CPhysConstraint 0x498);
//      public Source SDK 2013 game/server/physconstraint.cpp CRagdollConstraint::CreateConstraint;
//      callees server.dll:0x3f7e90 (FindWorld), 0x0b49a0 (CGameSceneNode::UpdateWorldSpace),
//              0xb8e9b0 (SetIdentityMatrix), 0xb8c8c0 (MatrixInverseGeneral), 0xb8ad30 (ConcatTransforms).
#include "source2/server_phys_hinge.h"
#include "source2/physics_object_body.h"

#define SF_RAGDOLL_ONLY_ANGULAR      0x0002 // public Source SDK game/server/physconstraint.cpp
#define SF_CONSTRAINT_START_INACTIVE 0x0004 // public Source SDK game/server/physconstraint.cpp

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                            // src: server.dll:0x0b49a0
void SetIdentityMatrix(matrix3x4_t& matrix);                                             // src: server.dll:0xb8e9b0
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                      // src: server.dll:0xb8c8c0; not MatrixInvert (0xb8cb30)
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30

inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

// src: public Source SDK vphysics/constraints.h constraint_breakableparams_t::Defaults
inline void ConstraintBreakableDefaults(constraint_breakableparams_t& params) {
    params.forceLimit = 0.0f;
    params.torqueLimit = 0.0f;
    params.strength = 1.0f;
    params.bodyMassScale[0] = 1.0f;
    params.bodyMassScale[1] = 1.0f;
    params.isActive = true;
}

// src: public Source SDK vphysics/constraints.h constraint_axislimit_t::Defaults
inline void ConstraintAxisLimitDefaults(constraint_axislimit_t& axis) {
    axis.flMinRotation = 0.0f;
    axis.flMaxRotation = 0.0f;
    axis.flMotorTargetAngSpeed = 0.0f;
    axis.flMotorMaxTorque = 0.0f;
}

// src: public Source SDK vphysics/constraints.h constraint_ragdollparams_t
struct constraint_ragdollparams_t {
    inline void Defaults() {
        ConstraintBreakableDefaults(constraint);
        isActive = true;
        SetIdentityMatrix(constraintToReference);
        SetIdentityMatrix(constraintToAttached);
        parentIndex = -1;
        childIndex = -1;
        ConstraintAxisLimitDefaults(axes[0]);
        ConstraintAxisLimitDefaults(axes[1]);
        ConstraintAxisLimitDefaults(axes[2]);
        onlyAngularLimits = false;
        useClockwiseRotations = false;
    }

    constraint_breakableparams_t constraint; // +0x00
    matrix3x4_t constraintToReference;       // +0x18
    matrix3x4_t constraintToAttached;        // +0x48
    int parentIndex;                         // +0x78
    int childIndex;                          // +0x7c
    constraint_axislimit_t axes[3];          // +0x80
    bool onlyAngularLimits;                  // +0xb0
    bool isActive;                           // +0xb1
    bool useClockwiseRotations;              // +0xb2
};
static_assert(offsetof(constraint_ragdollparams_t, constraintToReference) == 0x18, "constraintToReference");
static_assert(offsetof(constraint_ragdollparams_t, constraintToAttached) == 0x48, "constraintToAttached");
static_assert(offsetof(constraint_ragdollparams_t, parentIndex) == 0x78, "parentIndex");
static_assert(offsetof(constraint_ragdollparams_t, axes) == 0x80, "axes");
static_assert(offsetof(constraint_ragdollparams_t, onlyAngularLimits) == 0xb0, "onlyAngularLimits");
static_assert(offsetof(constraint_ragdollparams_t, isActive) == 0xb1, "isActive");
static_assert(offsetof(constraint_ragdollparams_t, useClockwiseRotations) == 0xb2, "useClockwiseRotations");

// ---- CRagdollConstraint (schema server.dll.json: sizeof 0x4c0, base CPhysConstraint 0x498) ----
class CRagdollConstraint : public CPhysConstraint {
public:
    IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info) override; // slot 212, server.dll:0x8ac3a0 (719 B)

    float m_xmin;      // +0x498
    float m_xmax;      // +0x49c
    float m_ymin;      // +0x4a0
    float m_ymax;      // +0x4a4
    float m_zmin;      // +0x4a8
    float m_zmax;      // +0x4ac
    float m_xfriction; // +0x4b0
    float m_yfriction; // +0x4b4
    float m_zfriction; // +0x4b8
};
static_assert(offsetof(CRagdollConstraint, m_xmin) == 0x498, "CRagdollConstraint::m_xmin");
static_assert(offsetof(CRagdollConstraint, m_zfriction) == 0x4b8, "CRagdollConstraint::m_zfriction");
static_assert(sizeof(CRagdollConstraint) == 0x4c0, "CRagdollConstraint size");

// server.dll:0x8ac3a0 (719 B, 3 chunks: 0x8ac3a0, 0x8ac5e6, 0x8ac644)
IPhysConstraintHandle* CRagdollConstraint::CreateConstraint(const hl_constraint_info_t& info) {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysConstraintWorld* pWorld = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup)->m_pWorld;
    if (!pWorld) {
        return nullptr;
    }

    constraint_ragdollparams_t ragdoll;
    ragdoll.Defaults();

    if (info.pObjects[0]) {
        matrix3x4_t refXform = info.pObjects[0]->GetPositionMatrix();
        matrix3x4_t invRef;
        MatrixInverseGeneral(refXform, invRef);
        ConcatTransforms(invRef, EntityToWorldTransform(this), ragdoll.constraintToReference);
    } else {
        SetIdentityMatrix(ragdoll.constraintToReference);
    }

    if (info.pObjects[1]) {
        matrix3x4_t attXform = info.pObjects[1]->GetPositionMatrix();
        matrix3x4_t invAtt;
        MatrixInverseGeneral(attXform, invAtt);
        ConcatTransforms(invAtt, EntityToWorldTransform(this), ragdoll.constraintToAttached);
    } else {
        SetIdentityMatrix(ragdoll.constraintToAttached);
    }

    ragdoll.axes[0].flMinRotation = m_xmin;
    ragdoll.axes[0].flMaxRotation = m_xmax;
    ragdoll.axes[0].flMotorTargetAngSpeed = 0.0f;
    ragdoll.axes[0].flMotorMaxTorque = m_xfriction;

    ragdoll.axes[1].flMinRotation = m_ymin;
    ragdoll.axes[1].flMaxRotation = m_ymax;
    ragdoll.axes[1].flMotorTargetAngSpeed = 0.0f;
    ragdoll.axes[1].flMotorMaxTorque = m_yfriction;

    ragdoll.axes[2].flMinRotation = m_zmin;
    ragdoll.axes[2].flMaxRotation = m_zmax;
    ragdoll.axes[2].flMotorTargetAngSpeed = 0.0f;
    ragdoll.axes[2].flMotorMaxTorque = m_zfriction;

    ragdoll.onlyAngularLimits = (m_spawnflags & SF_RAGDOLL_ONLY_ANGULAR) != 0;
    bool bStartInactive = (m_spawnflags & SF_CONSTRAINT_START_INACTIVE) != 0;
    if (bStartInactive) {
        ragdoll.isActive = false;
    }

    IPhysConstraintHandle* pConstraint = pWorld->CreateRagdollConstraint(
        info.pObjects[0], info.pObjects[1], EntityToWorldTransform(this), ragdoll);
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

    return pConstraint;
}
