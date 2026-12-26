// src: RTTI (.?AVCPhysConstraint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_constraint.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPhysConstraint methods (2 RVAs / 243 B):
//   DrawDebugGeometryOverlays (0x8a36c0, 138 B), UpdateOnRemove (0x8a4270, 105 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_constraint.h"

// server.dll:0x8a36c0 (138 B)
void CPhysConstraint::DrawDebugGeometryOverlays(uint64_t nDebugBits) {
    if ((nDebugBits & 0x2Cu) != 0 && m_pConstraint) {
        CPhysConstraintDebugDrawer(m_pConstraint).Draw(g_pPhysConstraintDebugOverlay);
        if (IPhysConstraintBody* pRef = m_pConstraint->GetReferenceObject()) {
            pRef->GetMotionType();
        }
        if (IPhysConstraintBody* pAtt = m_pConstraint->GetAttachedObject()) {
            pAtt->GetMotionType();
        }
    }
    Server_PhysConstraintBaseDrawDebug(this, nDebugBits);
}

// server.dll:0x8a4270 (105 B)
void CPhysConstraint::UpdateOnRemove() {
    Deactivate();
    if (m_pConstraint) {
        uint32_t nFlagsHigh = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
        CPhysConstraintWorldEntry* pEntry = g_pPhysConstraintMgr->FindWorld(m_worldGroupId, nFlagsHigh);
        pEntry->m_pWorld->DestroyConstraint(m_pConstraint);
        m_pConstraint = nullptr;
    }
    Server_PhysConstraintBaseUpdateOnRemove(this);
}
