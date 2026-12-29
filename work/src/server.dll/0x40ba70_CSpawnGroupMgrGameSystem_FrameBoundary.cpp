// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (CAutoGameSystem slot 29 @ server.dll:0x40ba70);
//      str "CSpawnGroupMgrGameSystem::FrameBoundary:  invoking unload of spawn group %s(%s)\n" @ 0xe32870.
//   CSpawnGroupMgrGameSystem::v29 (FrameBoundary, server.dll:0x40ba70, 418 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_spawngroup_mgr.h"
#include "source2/tier1/utlstring.h"

__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);                    // src: imp:tier0.dll
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll
extern int LOG_SPAWNGROUP_UNLOAD; // src: server.dll:0x1278cdc guess: channel name

static const SpawnGroupHandle_t CLIENT_ONLY_SPAWN_GROUP = 0x80000000;

static inline bool IsClientOnlySpawnGroup(SpawnGroupHandle_t hSpawnGroup) {
    return hSpawnGroup >= CLIENT_ONLY_SPAWN_GROUP && hSpawnGroup != 0xffffffff;
}

static inline CUtlString SpawnGroupHandleToString(SpawnGroupHandle_t hSpawnGroup) {
    CUtlString str;
    bool bClientOnly = IsClientOnlySpawnGroup(hSpawnGroup);
    str.Format(!bClientOnly ? "%u" : "CO-%u", bClientOnly ? hSpawnGroup - CLIENT_ONLY_SPAWN_GROUP : hSpawnGroup);
    return str;
}

static inline const char* GetSpawnGroupName(CSpawnGroupMgrGameSystem* pMgr, SpawnGroupHandle_t hSpawnGroup) {
    SpawnGroupEntry_t* pEntry = pMgr->FindSpawnGroup(hSpawnGroup);
    return pEntry ? pEntry->m_pSpawnGroup->GetName() : "";
}

// server.dll:0x40ba70 (418 B)
void CSpawnGroupMgrGameSystem::v29() {
    for (int i = 0; i < m_vecPendingGroups.Count(); ++i) {
        SpawnGroupHandle_t& hGroup = m_vecPendingGroups[i];
        LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_UNLOAD, static_cast<LoggingSeverity_t>(0))
            ? LoggingSystem_Log(
                  LOG_SPAWNGROUP_UNLOAD, static_cast<LoggingSeverity_t>(0),
                  "CSpawnGroupMgrGameSystem::FrameBoundary:  invoking unload of spawn group %s(%s)\n",
                  ::GetSpawnGroupName(this, hGroup),
                  SpawnGroupHandleToString(hGroup).Get())
            : 0;
        engine->UnloadSpawnGroup(hGroup, 0);
    }
    m_vecPendingGroups.Purge();
}
