// src: RTTI (.?AVCGenericConstraint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_generic_constraint.h);
//      reads server_phys_constraint.h and server_entities.h read-only.
// Reconstructed Source 2 server CGenericConstraint method (1 RVA / 58 B):
//   Activate (0x8ae780, 58 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_generic_constraint.h"

// server.dll:0x8ae780 (58 B)
void CGenericConstraint::Activate() {
    Server_PhysConstraintActivateBase(this);
    IPhysGenericConstraint* pConstraint = static_cast<IPhysGenericConstraint*>(static_cast<void*>(m_pConstraint));
    CGenericConstraintNotifyDelegate cb;
    cb.m_pfnCallback = &CGenericConstraint::OnNotifyForceReached;
    cb.m_pObject = this;
    pConstraint->SetNotifyDelegate(cb);
}
