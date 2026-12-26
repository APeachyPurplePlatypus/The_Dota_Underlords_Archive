// src: RTTI (.?AVCInfoSpawnGroupLandmark@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_info_spawngroup_landmark.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CInfoSpawnGroupLandmark method (1 RVA / 176 B):
//   Spawn (0x3adf50, 176 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_spawngroup_landmark.h"

// server.dll:0x3adf50 (176 B)
void CInfoSpawnGroupLandmark::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_SpawnGroupLandmarkRemoveKey(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_SpawnGroupLandmarkRemoveKey(pKV, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKV);
}
