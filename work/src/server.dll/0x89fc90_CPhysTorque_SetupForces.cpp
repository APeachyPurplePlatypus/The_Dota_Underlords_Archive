// src: public Source SDK game/server/physconstraint.cpp family (phys_torque) CPhysTorque::SetupForces; RTTI .?AVCPhysTorque@@ slot 210.
#include "source2/server_phys_force.h"
#include "source2/mathlib_vecmat.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0x89fc90 (129 B)
void CPhysTorque::SetupForces(IPhysicsObjectBody* pPhys, Vector& linear, Vector& angular) {
    linear.Init();
    matrix3x4_t transform = pPhys->GetTransform();
    Vector localAxis;
    VectorIRotate(&m_axis, transform, &localAxis);
    angular = localAxis * m_force;
}
