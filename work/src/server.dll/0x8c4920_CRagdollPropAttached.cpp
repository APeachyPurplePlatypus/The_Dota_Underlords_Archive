// src: RTTI (.?AVCRagdollPropAttached@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_ragdoll_prop_attached.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CRagdollPropAttached methods (2 RVAs / 224 B):
//   Activate (0x8c4920, 166 B), VPhysicsUpdate (0x8c6b70, 58 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_ragdoll_prop_attached.h"

// server.dll:0x8c4920 (166 B)
void CRagdollPropAttached::Activate(int nActivateType) {
    Server_RagdollAttachedBaseActivate(this, nActivateType);
    if (m_pActivationRecord) {
        InitRagdollFromRecord(m_pActivationRecord);
        ActivateRagdoll();
        SetupRagdollCollisions();
        if (m_bShouldDeleteActivationRecord) {
            delete static_cast<CRagdollActivationRecord*>(m_pActivationRecord);
        }
        m_pActivationRecord = nullptr;
    }
    if (m_pAttachedActivationRecord) {
        Server_RagdollAttachedRestoreAttached(this, m_pAttachedActivationRecord);
        ActivateRagdoll();
        SetupRagdollCollisions();
        if (m_bShouldDeleteAttachedActivationRecord) {
            delete m_pAttachedActivationRecord;
        }
        m_pAttachedActivationRecord = nullptr;
    }
}

// server.dll:0x8c6b70 (58 B)
void CRagdollPropAttached::VPhysicsUpdate(void* pPhysics) {
    if (m_bShouldDetach) {
        Server_RagdollAttachedDetach(this);
        m_bShouldDetach = false;
    }
    Server_RagdollAttachedBaseVPhysicsUpdate(this, pPhysics);
}
