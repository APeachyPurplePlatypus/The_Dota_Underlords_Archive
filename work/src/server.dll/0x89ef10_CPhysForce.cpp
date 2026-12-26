// src: RTTI (.?AVCPhysForce@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_force.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPhysForce methods (2 RVAs / 145 B):
//   UpdateOnRemove (0x89ef10, 93 B), OnRestore (0x89f040, 52 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_force.h"

// server.dll:0x89ef10 (93 B)
void CPhysForce::UpdateOnRemove() {
    if (m_pController) {
        GetPhysicsWorld(this)->DestroyMotionController(m_pController);
        m_pController = nullptr;
    }
    CBaseEntity::UpdateOnRemove();
}

// server.dll:0x89f040 (52 B)
void CPhysForce::OnRestore() {
    CBaseEntity::OnRestore();
    if (m_pController) {
        m_pController->SetEventHandler(&m_integrator);
    }
    m_wasRestored = true;
}
