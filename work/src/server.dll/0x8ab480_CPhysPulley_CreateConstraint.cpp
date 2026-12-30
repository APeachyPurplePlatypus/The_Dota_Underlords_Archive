// src: RTTI (.?AVCPhysPulley@@ in server.dll, primary vtable slot 212 -> 0x8ab480);
//      schema (work/schemas/server.dll.json: CPhysPulley 0x4c8, base CPhysConstraint 0x498);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysPulley::CreateConstraint;
//      callees server.dll:0x3f7e90 (FindWorld), 0x0b49a0 (CGameSceneNode::UpdateWorldSpace),
//              0xb8f470 (VectorTransform).
#include "source2/server_phys_hinge.h"
#include "source2/physics_object_body.h"
#include "source2/mathlib_vector_inlines.h"

#define SF_PULLEY_RIGID              0x0002 // public Source SDK game/server/physconstraint.cpp
#define SF_CONSTRAINT_START_INACTIVE 0x0004 // public Source SDK game/server/physconstraint.cpp

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                                       // src: server.dll:0x0b49a0
void VectorTransform(const Vector& in1, const matrix3x4_t& in2, Vector& out);                       // src: server.dll:0xb8f470

// src: public Source SDK vphysics/constraints.h constraint_breakableparams_t::Defaults
inline void ConstraintBreakableDefaults(constraint_breakableparams_t& params) {
    params.forceLimit = 0.0f;
    params.torqueLimit = 0.0f;
    params.strength = 1.0f;
    params.bodyMassScale[0] = 1.0f;
    params.bodyMassScale[1] = 1.0f;
    params.isActive = true;
}

// src: public Source SDK vphysics/constraints.h constraint_pulleyparams_t
struct constraint_pulleyparams_t {
    inline void Defaults() {
        ConstraintBreakableDefaults(constraint);
        pulleyPosition[0].x = 0.0f;
        pulleyPosition[0].y = 0.0f;
        pulleyPosition[0].z = 0.0f;
        pulleyPosition[1].x = 0.0f;
        pulleyPosition[1].y = 0.0f;
        pulleyPosition[1].z = 0.0f;
        objectPosition[0].x = 0.0f;
        objectPosition[0].y = 0.0f;
        objectPosition[0].z = 0.0f;
        objectPosition[1].x = 0.0f;
        objectPosition[1].y = 0.0f;
        objectPosition[1].z = 0.0f;
        totalLength = 1.0f;
        gearRatio = 1.0f;
        isRigid = false;
    }

    constraint_breakableparams_t constraint; // +0x00
    Vector pulleyPosition[2];                // +0x18
    Vector objectPosition[2];                // +0x30
    float totalLength;                       // +0x48
    float gearRatio;                         // +0x4c
    bool isRigid;                            // +0x50
};
static_assert(offsetof(constraint_pulleyparams_t, pulleyPosition) == 0x18, "constraint_pulleyparams_t::pulleyPosition");
static_assert(offsetof(constraint_pulleyparams_t, objectPosition) == 0x30, "constraint_pulleyparams_t::objectPosition");
static_assert(offsetof(constraint_pulleyparams_t, totalLength) == 0x48, "constraint_pulleyparams_t::totalLength");
static_assert(offsetof(constraint_pulleyparams_t, gearRatio) == 0x4c, "constraint_pulleyparams_t::gearRatio");
static_assert(offsetof(constraint_pulleyparams_t, isRigid) == 0x50, "constraint_pulleyparams_t::isRigid");

// ---- CPhysPulley (schema server.dll.json: sizeof 0x4c8, base CPhysConstraint 0x498) ----
class CPhysPulley : public CPhysConstraint {
public:
    IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info) override; // slot 212, server.dll:0x8ab480 (658 B)

    Vector m_position2;  // +0x498
    Vector m_offset[2];  // +0x4a4
    float m_addLength;   // +0x4bc
    float m_gearRatio;   // +0x4c0
};
static_assert(offsetof(CPhysPulley, m_position2) == 0x498, "CPhysPulley::m_position2");
static_assert(offsetof(CPhysPulley, m_offset) == 0x4a4, "CPhysPulley::m_offset");
static_assert(offsetof(CPhysPulley, m_addLength) == 0x4bc, "CPhysPulley::m_addLength");
static_assert(offsetof(CPhysPulley, m_gearRatio) == 0x4c0, "CPhysPulley::m_gearRatio");
static_assert(sizeof(CPhysPulley) == 0x4c8, "CPhysPulley size");

// server.dll:0x8ab480 (658 B, 3 chunks: 0x8ab480, 0x8ab4cc, 0x8ab688)
IPhysConstraintHandle* CPhysPulley::CreateConstraint(const hl_constraint_info_t& info) {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysConstraintWorld* pWorld = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup)->m_pWorld;
    if (!pWorld) {
        return nullptr;
    }

    constraint_pulleyparams_t pulley;
    pulley.Defaults();

    CGameSceneNode* pSceneNode = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode);
    pulley.pulleyPosition[0] = pSceneNode->m_vecAbsOrigin;
    pulley.pulleyPosition[1] = m_position2;

    Vector worldPosition[2];
    VectorTransform(info.objectPosition[0], info.pObjects[0]->GetPositionMatrix(), worldPosition[0]);
    VectorTransform(info.objectPosition[1], info.pObjects[1]->GetPositionMatrix(), worldPosition[1]);

    for (int i = 0; i < 2; i++) {
        pulley.objectPosition[i] = info.objectPosition[i];
        m_offset[i] = info.objectPosition[i];
    }

    pulley.totalLength = (worldPosition[0] - pulley.pulleyPosition[0]).Length() + m_addLength +
                         (worldPosition[1] - pulley.pulleyPosition[1]).Length() * m_gearRatio;
    if (m_gearRatio != 0.0f) {
        pulley.gearRatio = m_gearRatio;
    }

    ConstraintBreakableDefaults(pulley.constraint);
    pulley.constraint.forceLimit = m_forceLimit;
    pulley.constraint.torqueLimit = m_torqueLimit;
    pulley.constraint.isActive = !(m_spawnflags & SF_CONSTRAINT_START_INACTIVE);
    pulley.constraint.bodyMassScale[0] = info.massScale[0];
    pulley.constraint.bodyMassScale[1] = info.massScale[1];

    if (m_spawnflags & SF_PULLEY_RIGID) {
        pulley.isRigid = true;
    }

    return pWorld->CreatePulleyConstraint(info.pObjects[0], info.pObjects[1], pulley);
}
