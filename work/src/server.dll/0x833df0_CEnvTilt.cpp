// src: RTTI (.?AVCEnvTilt@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_tilt.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n",
//           "env_shake %s with \"Don't shake view\" spawnflag set without \"Shake physics\" or \"Shake ropes\" spawnflags set.\n");
//      imp (tier0.dll!Warning, tier0.dll!DevWarning);
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CEnvTilt method (1 RVA / 250 B):
//   Spawn (0x833df0, 250 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_tilt.h"

// server.dll:0x833df0 (250 B)
void CEnvTilt::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        EnvTiltDetail::EntityKVRemoveKey(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        EnvTiltDetail::EntityKVRemoveKey(pKV, 0x158de25fu);
    }
    EnvTiltDetail::BaseEntitySpawn(this, pKV);
    EnvTiltDetail::EntitySetMoveType(this, 0, 0);
    if ((m_spawnflags & 1u) != 0) {
        m_Radius = 0.0f;
    }
    bool bDontShakeView = (m_spawnflags & 0x20u) == 0x20u;
    if (bDontShakeView && (m_spawnflags & 0x18u) == 0) {
        DevWarning(
            "env_shake %s with \"Don't shake view\" spawnflag set without \"Shake physics\" or \"Shake ropes\" spawnflags set.\n",
            EnvTiltDetail::EntityIdentityGetDebugName(m_pEntity));
    }
}
