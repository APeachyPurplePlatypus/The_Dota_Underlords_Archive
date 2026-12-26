// Link-time (/GL) group: server.dll:0x407f50 CSpawnGroupMgrGameSystem::AllocateSpawnGroup (602 B, 5ch) and its callee
// server.dll:0x411cf0 CUtlRBTree::Insert (378 B). Under /GL, the link drops the constant insertion mode (0).
// src: str "%s:  CSpawnGroupMgrGameSystem::AllocateSpawnGroup( %s ):  spawn group already allocated!\n";
//      RTTI slot 0 of .?AVCSpawnGroupMgrGameSystem@@; spawngroupmgrgamesystem.cpp line 628.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include "source2/server_spawngroup_mgr.h"
#include "source2/tier1/utlstring.h"
#include "../tus/include/utlrbtree_insert_body.h"

__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);                    // src: imp:tier0.dll
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll
extern int LOG_SPAWNGROUP; // src: server.dll:0x127ebec

static const SpawnGroupHandle_t CLIENT_ONLY_SPAWN_GROUP = 0x80000000; // guess: name; handles from here on are printed as "CO-" and a number

static inline bool IsClientOnlySpawnGroup(SpawnGroupHandle_t hSpawnGroup) { // guess: name
    return hSpawnGroup >= CLIENT_ONLY_SPAWN_GROUP && hSpawnGroup != 0xffffffff;
}

static inline CUtlString SpawnGroupHandleToString(SpawnGroupHandle_t hSpawnGroup) { // guess: name
    CUtlString str;
    bool bClientOnly = IsClientOnlySpawnGroup(hSpawnGroup);
    str.Format(!bClientOnly ? "%u" : "CO-%u", bClientOnly ? hSpawnGroup - CLIENT_ONLY_SPAWN_GROUP : hSpawnGroup);
    return str;
}

// server.dll:0x407f50 (602 B, 5ch)
void CSpawnGroupMgrGameSystem::AllocateSpawnGroup(SpawnGroupHandle_t hSpawnGroup, IGameSpawnGroup* pSpawnGroup) {
    SpawnGroupEntry_t* pEntry = new SpawnGroupEntry_t;
    pEntry->m_pSpawnGroup = pSpawnGroup;

    m_Mutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\spawngroupmgrgamesystem.cpp", 628);

    if (m_mapGroups.FindKey(hSpawnGroup) != m_mapGroups.InvalidIndex()) {
        LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_ASSERT)
            ? LoggingSystem_Log(LOG_SPAWNGROUP, LS_ASSERT, "%s:  CSpawnGroupMgrGameSystem::AllocateSpawnGroup( %s ):  spawn group already allocated!\n",
                                "SV", SpawnGroupHandleToString(hSpawnGroup).Get())
            : 0;
    }

    m_mapGroups.Insert(hSpawnGroup, pEntry);
    m_Mutex.Unlock();
}
