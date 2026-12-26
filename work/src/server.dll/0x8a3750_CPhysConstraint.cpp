#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_phys_constraint.h"

// src: RTTI - CPhysConstraint slot 17, server.dll:0x8a3750
// src: guess - restore the force notification after the base entity callback.
void CPhysConstraint::OnRestore() {
    CBaseEntity::OnRestore();
    if (m_pConstraint && m_forceLimit > 0.0f) {
        CPhysConstraintNotifyDelegate notify{this, &CPhysConstraint::OnNotifyForceReached};
        m_pConstraint->SetNotifyDelegate(notify);
    }
}
