// src: RTTI (.?AVCPhysicsShake@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_physics_shake.h);
//      reads client_entities.h read-only.
// Reconstructed Source 2 server CPhysicsShake method (1 RVA / 177 B, exact-refs):
//   Simulate (0x831470, 177 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_physics_shake.h"

// server.dll:0x831470 (177 B, exact-refs)
int32_t CPhysicsShake::Simulate(
    void* pController,
    PhysicsShakeDetail::IPhysicsMotionObject* pObject,
    float flDeltaTime,
    Vector& linear,
    Vector& angular)
{
    (void)pController;
    (void)flDeltaTime;
    Vector vecPoint;
    if (!pObject->GetContactPoint(&vecPoint)) {
        return 0;
    }
    float flScale = pObject->GetMassScale() * 0.4f + 1.0f;
    Vector vecScaledForce;
    vecScaledForce.x = m_force.x * flScale;
    vecScaledForce.y = m_force.y * flScale;
    vecScaledForce.z = m_force.z * flScale;
    pObject->CalculateVelocityOffset(vecScaledForce, vecPoint, linear, angular);
    return 2;
}
