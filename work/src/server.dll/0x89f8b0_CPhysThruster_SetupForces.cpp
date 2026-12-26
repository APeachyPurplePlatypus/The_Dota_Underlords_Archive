// src: public Source SDK game/server/physconstraint.cpp family (phys_thruster) CPhysThruster::SetupForces; RTTI .?AVCPhysThruster@@ slot 210.
#include "source2/server_phys_force.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_physics_object.h"
#include "source2/mathlib_vecmat.h"
#include "source2/mathlib/vector_inlines.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: server.dll:0xb88db0
void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                        // src: server.dll:0x0b49a0

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the transform lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

// server.dll:0x89f8b0 (496 B)
void CPhysThruster::SetupForces(IPhysicsObjectBody* pPhys, Vector& linear, Vector& angular) {
    Vector thrustVector;
    AngleVectors(GetLocalAngles(), &thrustVector, nullptr, nullptr);
    thrustVector *= m_force * 1000.0f;

    if (m_spawnflags & SF_THRUST_LOCAL_ORIENTATION) {
        Vector worldOffset, worldThrust, worldLinear, worldAngular;
        pPhys->LocalToWorld(&worldOffset, m_localOrigin);
        pPhys->LocalToWorldVector(&worldThrust, thrustVector);
        pPhys->CalculateVelocityOffset(worldThrust, worldOffset, &worldLinear, &worldAngular);
        pPhys->WorldToLocalVector(&linear, worldLinear);
        pPhys->WorldToLocalVector(&angular, worldAngular);
    } else {
        Vector origin;
        VectorTransform(&m_localOrigin, EntityToWorldTransform(EntityInstanceFromHandle(g_pEntityList, m_attachedObject)), &origin);
        pPhys->CalculateVelocityOffset(thrustVector, origin, &linear, &angular);
    }

    if (!(m_spawnflags & SF_THRUST_FORCE))
        linear.Init();
    if (!(m_spawnflags & SF_THRUST_TORQUE))
        angular.Init();
}
