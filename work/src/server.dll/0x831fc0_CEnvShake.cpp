// src: RTTI (.?AVCEnvShake@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_shake.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n",
//           "env_shake %s with \"Don't shake view\" spawnflag set without \"Shake physics\" or \"Shake ropes\" spawnflags set.\n");
//      imp (tier0.dll!Warning, tier0.dll!?DevWarning@@YAXPEBDZZ);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvShake methods (2 RVAs / 332 B):
//   UpdateOnRemove (0x831fc0, 82 B), Spawn (0x832060, 250 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_shake.h"

// server.dll:0x831fc0 (82 B)
void CEnvShake::UpdateOnRemove() {
    if (m_pShakeController) {
        uint32_t nFlagsHigh = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
        CShakePhysicsWorldHandle* pWorldHandle = g_pShakePhysicsSystem->GetWorld(m_worldGroupId, nFlagsHigh);
        pWorldHandle->m_pWorld->DestroyMotionController(m_pShakeController);
    }
    Server_EnvShakeBaseUpdateOnRemove(this);
}

// server.dll:0x832060 (250 B)
void CEnvShake::Spawn(CEntityKeyValues* pKeyValues) {
    if (pKeyValues->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_EnvShakeRemoveKVKey(pKeyValues, 0xb20e433du);
    }
    if (pKeyValues->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_EnvShakeRemoveKVKey(pKeyValues, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKeyValues);
    Server_EnvShakeSetMoveType(this, 0, 0);
    if ((m_spawnflags & 1u) != 0) {
        m_Radius = 0.0f;
    }
    bool bDontShakeView = (m_spawnflags & 0x20u) != 0;
    if (bDontShakeView && (m_spawnflags & 0x18u) == 0) {
        DevWarning(
            "env_shake %s with \"Don't shake view\" spawnflag set without \"Shake physics\" or \"Shake ropes\" spawnflags set.\n",
            Server_EntityIdentityGetName(m_pEntity));
    }
}
