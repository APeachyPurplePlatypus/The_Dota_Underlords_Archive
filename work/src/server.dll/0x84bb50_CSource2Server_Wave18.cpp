// src: RTTI (.?AVCSource2Server@@, .?AVCSource2GameEntities@@ in server.dll);
//      str (`"Forcing S1 g_pNetworkStringTable to use version from engine.dll\n"`, `"error"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      schema (work/schemas/server.dll.json via work/include/source2/server_gameinterface.h)
// Reconstructed Source 2 server game interface methods (3 RVAs / 334 B):
//   CSource2Server::CreateNetworkStringTables (0x84bb50, 168 B),
//   CSource2Server::QueryEntityKeyValues (0x84be00, 110 B),
//   CSource2GameEntities::Disconnect (0x769e70, 56 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gameinterface.h"
#include "../../include/source2/server_world_gamesystem.h" // g_pWorldEntitySystem

// server.dll:0x84bb50 (168 B, slot 13)
void CSource2Server::CreateNetworkStringTables() {
    if (g_pNetworkStringTableS1 != g_pNetworkStringTableEngine) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "Forcing S1 g_pNetworkStringTable to use version from engine.dll\n");
        }
        g_pNetworkStringTableS1 = g_pNetworkStringTableEngine;
    }
    INetworkStringTableInitHelper* pHelper = &g_NetworkStringTableHelper;
    pHelper->CreateTables();
    pHelper->PopulateTables();
    g_pServerStringTableOps->RegisterTable(true, "error", -1, nullptr);
    g_pSavedServerStringTableAux = g_pServerStringTableAux;
}

// server.dll:0x84be00 (110 B, slot 63)
bool CSource2Server::QueryEntityKeyValues(void* pArg1, void* pArg2) {
    CUtlStringOwnedVector vecEntries;
    CUtlStringOwned strSummary;
    IEntitySystemAuxServer* pAux = static_cast<IEntitySystemAuxServer*>(g_pWorldEntitySystem->m_pListenerAux);
    pAux->QuerySpawnGroupEntities(pArg1, &vecEntries, pArg2, false, 0, &strSummary);
    return true;
}

// server.dll:0x769e70 (56 B, slot 1)
void CSource2GameEntities::Disconnect() {
    Tier3_DisconnectEntity2(this);
    Tier2_DisconnectExtra(m_vecEntityListeners.m_Memory.m_pMemory, m_vecEntityListeners.m_Size);
    while (m_nConnectRefCount > 0) {
        Tier2_DisconnectLibraries();
        --m_nConnectRefCount;
    }
    Tier1_DisconnectLibraries();
}
