// src: RTTI (.?AVCNavGameSystem@@ in server.dll, COL off=0x0);
//      str ("CNavGameSystem::ActiveSpawnGroupChanged(%s) switching nav mesh\n", "");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      reads work/include/source2/server_nav_gamesystem.h & entity_common.h read-only.
// Reconstructed Source 2 server CNavGameSystem methods (1 RVA / 126 B):
//   ActiveSpawnGroupChanged (0xa04400, 126 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_gamesystem.h"

// server.dll:0xa04400 (126 B)
void CNavGameSystem::ActiveSpawnGroupChanged(const CNavSpawnGroupChangedEvent* pEvent) {
    if (LoggingSystem_IsChannelEnabled(g_LogChannelNav, LS_MESSAGE)) {
        const char* pszName = pEvent->m_pszMapName ? pEvent->m_pszMapName : "";
        LoggingSystem_Log(
            g_LogChannelNav,
            LS_MESSAGE,
            "CNavGameSystem::ActiveSpawnGroupChanged(%s) switching nav mesh\n",
            pszName);
    }
    const char* pszMap = pEvent->m_pszMapName ? pEvent->m_pszMapName : "";
    SwitchNavMesh(pszMap, pEvent->m_nGroupType == 0);
}
