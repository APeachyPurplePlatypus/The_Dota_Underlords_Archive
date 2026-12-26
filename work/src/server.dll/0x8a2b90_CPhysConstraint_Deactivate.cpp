// src: RTTI .?AVCPhysConstraint@@ (vtable server.dll:0xf4bdd8 slot 210); public Source SDK 2013
//      game/server/physconstraint.cpp CPhysConstraint::Deactivate / ClearStaticFlag, physics_shared.h PhysClearGameFlags.
#include "source2/server_phys_constraint.h"

#define FVPHYSICS_CONSTRAINT_STATIC 0x0002 // public SDK vphysics_interface.h

inline void PhysClearGameFlags(IPhysConstraintBody* pPhysics, unsigned short flags) {
    unsigned short gameFlags = pPhysics->GetGameFlags() & ~flags;
    pPhysics->SetGameFlags(gameFlags);
}

// src: public SDK CPhysConstraint::ClearStaticFlag
inline void ClearStaticFlag(IPhysConstraintBody* pObj) {
    if (!pObj) {
        return;
    }
    PhysClearGameFlags(pObj, FVPHYSICS_CONSTRAINT_STATIC);
}

// server.dll:0x8a2b90 (164 B)
void CPhysConstraint::Deactivate() {
    if (!m_pConstraint) {
        return;
    }
    m_pConstraint->Deactivate();
    ClearStaticFlag(m_pConstraint->GetReferenceObject());
    ClearStaticFlag(m_pConstraint->GetAttachedObject());
}
