// src: RTTI (.?AVCPhysicsSpring@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_physics_spring.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPhysicsSpring method (1 RVA / 86 B):
//   UpdateOnRemove (0x8cec70, 86 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_physics_spring.h"

// server.dll:0x8cec70 (86 B)
void CPhysicsSpring::UpdateOnRemove() {
    uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    CPhysSpringWorld* pWorld = Server_PhysSpringGetWorld(g_pPhysSpringMgr, static_cast<int32_t>(m_worldGroupId), nSpawnGroup);
    pWorld->m_pEnv->DestroySpring(m_pSpring);
    m_pSpring = nullptr;
    Server_PhysSpringBaseUpdateOnRemove(this);
}
