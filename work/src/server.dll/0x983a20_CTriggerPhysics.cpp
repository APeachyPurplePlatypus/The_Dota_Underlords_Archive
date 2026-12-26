// src: RTTI (.?AVCTriggerPhysics@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_physics.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerPhysics methods (2 RVAs / 145 B):
//   UpdateOnRemove (0x983c50, 93 B), OnRestore (0x983cb0, 52 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_physics.h"

// server.dll:0x983c50 (93 B)
void CTriggerPhysics::UpdateOnRemove() {
    if (m_pController) {
        uint32_t nSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
        CTriggerPhysicsWorld* pWorld = Server_TriggerPhysGetWorld(g_pTriggerPhysicsMgr, static_cast<int32_t>(m_worldGroupId), nSpawnGroup);
        pWorld->m_pEnv->DestroyMotionController(m_pController);
        m_pController = nullptr;
    }
    Server_TriggerPhysBaseUpdateOnRemove(this);
}

// server.dll:0x983cb0 (52 B)
void CTriggerPhysics::OnRestore() {
    CBaseEntity::OnRestore();
    if (m_pController) {
        m_pController->SetEventHandler(static_cast<ITriggerPhysicsMotionEvent*>(this));
    }
    m_bConvertToDebrisWhenPossible = true;
}
