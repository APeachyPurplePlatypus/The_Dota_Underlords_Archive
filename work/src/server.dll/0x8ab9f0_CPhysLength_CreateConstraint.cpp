// src: RTTI (.?AVCPhysLength@@ in server.dll, primary vtable slot 212 -> 0x8ab9f0);
//      schema (work/schemas/server.dll.json: CPhysLength 0x4c8, base CPhysConstraint 0x498);
//      str ("phys_length_frequency" @ server.dll:0x1288510, "phys_length_damping_ratio" @ server.dll:0x12885a0);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysLength::CreateConstraint;
//      callees server.dll:0x3f7e90 (FindWorld), 0x0b49a0 (CGameSceneNode::UpdateWorldSpace),
//              0xbcf220 (constraint_lengthparams_t::InitWorldspace), 0xbcef80 (Call_Virtual_Then_Virtual).
#include "source2/server_phys_hinge.h"
#include "source2/server_physics_spring.h"

#define SF_LENGTH_RIGID              0x0002 // public Source SDK game/server/physconstraint.cpp
#define SF_CONSTRAINT_START_INACTIVE 0x0004 // public Source SDK game/server/physconstraint.cpp

extern ConVar phys_length_frequency;     // src: server.dll:0x1288510 ("phys_length_frequency")
extern ConVar phys_length_damping_ratio; // src: server.dll:0x12885a0 ("phys_length_damping_ratio")

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

// src: public Source SDK vphysics/constraints.h constraint_breakableparams_t::Defaults
inline void ConstraintBreakableDefaults(constraint_breakableparams_t& params) {
    params.forceLimit = 0.0f;
    params.torqueLimit = 0.0f;
    params.strength = 1.0f;
    params.bodyMassScale[0] = 1.0f;
    params.bodyMassScale[1] = 1.0f;
    params.isActive = true;
}

// src: public Source SDK vphysics/constraints.h constraint_lengthparams_t
struct constraint_lengthparams_t {
    inline void Defaults() {
        ConstraintBreakableDefaults(constraint);
        objectPosition[0].x = 0.0f;
        objectPosition[0].y = 0.0f;
        objectPosition[0].z = 0.0f;
        objectPosition[1].x = 0.0f;
        objectPosition[1].y = 0.0f;
        objectPosition[1].z = 0.0f;
        totalLength = 1.0f;
        minLength = 0.0f;
    }

    void InitWorldspace(const IPhysicsObjectBody* pRef, const IPhysicsObjectBody* pAttached,
                        const Vector& refPosition, const Vector& attachedPosition, bool rigid); // src: server.dll:0xbcf220

    constraint_breakableparams_t constraint; // +0x00
    Vector objectPosition[2];                // +0x18
    float totalLength;                       // +0x30
    float minLength;                         // +0x34
};
static_assert(offsetof(constraint_lengthparams_t, totalLength) == 0x30, "constraint_lengthparams_t::totalLength");

// ---- CPhysLength (schema server.dll.json: sizeof 0x4c8, base CPhysConstraint 0x498) ----
class CPhysLength : public CPhysConstraint {
public:
    IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info) override; // slot 212, server.dll:0x8ab9f0 (585 B)

    Vector m_offset[2];  // +0x498
    Vector m_vecAttach;  // +0x4b0
    float m_addLength;   // +0x4bc
    float m_minLength;   // +0x4c0
    float m_totalLength; // +0x4c4
};
static_assert(offsetof(CPhysLength, m_offset) == 0x498, "CPhysLength::m_offset");
static_assert(offsetof(CPhysLength, m_vecAttach) == 0x4b0, "CPhysLength::m_vecAttach");
static_assert(offsetof(CPhysLength, m_totalLength) == 0x4c4, "CPhysLength::m_totalLength");
static_assert(sizeof(CPhysLength) == 0x4c8, "CPhysLength size");

// server.dll:0x8ab9f0 (585 B)
IPhysConstraintHandle* CPhysLength::CreateConstraint(const hl_constraint_info_t& info) {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysConstraintWorld* pWorld = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nSpawnGroup)->m_pWorld;
    if (!pWorld) {
        return nullptr;
    }

    constraint_lengthparams_t length;
    length.Defaults();

    Vector position[2];
    CGameSceneNode* pSceneNode = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode);
    position[0] = pSceneNode->m_vecAbsOrigin;
    position[1] = m_vecAttach;

    int index0 = info.swapped ? 1 : 0;
    int index1 = info.swapped ? 0 : 1;
    length.InitWorldspace(info.pObjects[0], info.pObjects[1], position[index0], position[index1], false);
    length.totalLength += m_addLength;
    length.minLength = m_minLength;
    m_totalLength = length.totalLength;

    bool bRigid = (m_spawnflags & SF_LENGTH_RIGID) != 0;
    if (bRigid) {
        length.minLength = length.totalLength;
    }

    for (int i = 0; i < 2; i++) {
        m_offset[i] = length.objectPosition[i];
    }

    ConstraintBreakableDefaults(length.constraint);
    length.constraint.forceLimit = m_forceLimit;
    length.constraint.torqueLimit = m_torqueLimit;
    length.constraint.isActive = !(m_spawnflags & SF_CONSTRAINT_START_INACTIVE);
    length.constraint.bodyMassScale[0] = info.massScale[0];
    length.constraint.bodyMassScale[1] = info.massScale[1];

    IPhysConstraintHandle* pConstraint = pWorld->CreateLengthConstraint(info.pObjects[0], info.pObjects[1], length);
    if (pConstraint) {
        CPhysicsSpringJointRef spring;
        Call_Virtual_Then_Virtual(&spring, pConstraint);
        spring->SetFrequency(phys_length_frequency.GetFloat());
        spring->SetDampingRatio(phys_length_damping_ratio.GetFloat());
    }
    return pConstraint;
}
