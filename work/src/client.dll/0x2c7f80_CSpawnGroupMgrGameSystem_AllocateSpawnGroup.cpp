// Link-time (/GL) group: client.dll:0x2c7f80 CSpawnGroupMgrGameSystem::AllocateSpawnGroup (574 B, 5ch).
// Under /GL with utlrbtree_insert_body.h, the link drops the constant insertion mode (0) on m_Groups.Insert.
// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (vtable client.dll:0xd78cb0, slot 0);
//      str "%s:  CSpawnGroupMgrGameSystem::AllocateSpawnGroup( %s ):  spawn group already allocated!\n" (0xd7e220),
//      "CO-%u" (0xd79260), spawngroupmgrgamesystem.cpp line 0x274.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_spawngroup_mgr.h"
#include "source2/gameeventmanager.h"
#include "../tus/include/utlrbtree_insert_body.h"

static const char* const kSpawnGroupMgrFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\spawngroupmgrgamesystem.cpp";

extern int g_LogChannelSpawnGroup; // src: client.dll:0x115ac8c; guess: name

static const LoggingSeverity_t k_nSpawnGroupWarning = static_cast<LoggingSeverity_t>(2);

static inline bool IsClientOnlySpawnGroup(SpawnGroupHandle_t hSpawnGroup) {
    return hSpawnGroup >= 0x80000000u && hSpawnGroup != 0xffffffffu;
}

static inline CSpawnGroupString SpawnGroupHandleToString(SpawnGroupHandle_t hSpawnGroup) {
    CSpawnGroupString strHandle;
    if (IsClientOnlySpawnGroup(hSpawnGroup))
        strHandle.Format("CO-%u", hSpawnGroup - 0x80000000u);
    else
        strHandle.Format("%u", hSpawnGroup);
    return strHandle;
}

// client.dll:0x2c7f80 (574 B, 5ch)
void CSpawnGroupMgrGameSystem::AllocateSpawnGroup(SpawnGroupHandle_t hSpawnGroup, ISpawnGroup* pSpawnGroup) {
    ClientSpawnGroupEntry_t* pEntry = new ClientSpawnGroupEntry_t;
    pEntry->m_pSpawnGroup = pSpawnGroup;

    reinterpret_cast<CThreadFastMutex&>(m_Lock).Lock(kSpawnGroupMgrFile, 0x274);
    if (m_Groups.FindKey(hSpawnGroup) != m_Groups.InvalidIndex()) {
        LoggingSystem_IsChannelEnabled(g_LogChannelSpawnGroup, k_nSpawnGroupWarning) &&
            LoggingSystem_Log(g_LogChannelSpawnGroup, k_nSpawnGroupWarning,
                              "%s:  CSpawnGroupMgrGameSystem::AllocateSpawnGroup( %s ):  spawn group already allocated!\n", "CL",
                              SpawnGroupHandleToString(hSpawnGroup).Get());
    }
    m_Groups.Insert(hSpawnGroup, pEntry);
    reinterpret_cast<CThreadFastMutex&>(m_Lock).Unlock();
}
