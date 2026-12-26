// src: RTTI (.?AVCPhysHinge@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_hinge.h);
//      reads server_phys_constraint.h & server_entities.h read-only.
// Reconstructed Source 2 server CPhysHinge methods (1 RVA / 132 B):
//   OnHingePhysicsUpdate (0x8a5ba0, 132 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, `/fp:fast`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_hinge.h"

// server.dll:0x8a5ba0 (132 B, IPhysHingeCallback secondary-base thunk)
void CPhysHinge::OnHingePhysicsUpdate(void* pContext, bool bApplyFriction) {
    (void)pContext;
    if (m_pConstraint && m_pConstraint->GetReferenceObject() && m_pConstraint->GetAttachedObject() && m_pConstraint->GetConstraintType() == 3 && bApplyFriction) {
        CPhysHingeMotor motor(m_pConstraint);
        if (m_hingeFriction > 0.0f) {
            IPhysHingeMotor* pMotor = &motor;
            pMotor->ApplyFriction(m_hingeFriction);
        }
    }
}
