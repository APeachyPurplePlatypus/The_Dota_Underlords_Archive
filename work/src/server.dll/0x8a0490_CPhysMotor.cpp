// src: RTTI (.?AVCPhysMotor@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_motor.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPhysMotor method (1 RVA / 116 B):
//   UpdateOnRemove (0x8a0490, 116 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_motor.h"

// server.dll:0x8a0490 (116 B)
void CPhysMotor::UpdateOnRemove() {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IPhysMotorEnv* pEnv = Server_PhysMotorGetWorld(g_pPhysMotorMgr, static_cast<int32_t>(m_worldGroupId), nSpawnGroup)->m_pEnv;
    if (m_pConstraint) {
        pEnv->DestroyConstraint(m_pConstraint);
    }
    if (m_pController) {
        pEnv->DestroyController(m_pController);
    }
    Server_PhysMotorBaseUpdateOnRemove(this);
}
