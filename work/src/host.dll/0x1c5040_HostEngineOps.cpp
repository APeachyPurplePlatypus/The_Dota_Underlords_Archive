// src: host.dll:0x1c5040 (CSource2HostBase::Disconnect),
//      host.dll:0x1e61a0..0x1e6368 (CGameSystem2HostHook::LoopActivateAllSystems),
//      host.dll:0x1eda60 (CSource2HostBase::Shutdown)
// Reconstructed Source 2 Translation Unit: host engine system operations.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_systems.h"

extern CUtlVectorKV3<GameSystemSlot_t> g_vecHostSystems; // src: host.dll:0x39a730
extern CUtlVectorKV3<void*> g_vecActiveHostSystems;      // src: host.dll:0x39a718

void CSource2HostBase::Disconnect() { // src: host.dll:0x1c5040 (56B)
    DisconnectGameInterfacesHost();
    UnregisterSchemaEntriesHost(m_pSchemaEntries, m_nSchemaEntryCount);
    while (m_nSchemaConnectCount > 0) {
        DisconnectSchemaModuleHost();
        --m_nSchemaConnectCount;
    }
    DisconnectTier1Libraries();
}

void CSource2HostBase::Shutdown() { // src: host.dll:0x1eda60 (33B)
    if (g_pCVarHost) {
        ConVar_UnregisterHost();
    }
    UnregisterGameInterfacesA();
    UnregisterGameInterfacesB();
}

void CGameSystem2HostHook::LoopActivateAllSystems() { // src: host.dll:0x1e61a0 (456B, 5 chunks)
    if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM_HOST, 1)) {
        LoggingSystem_Log(LOG_GAMESYSTEM_HOST, 1, "%s:  IGameSystem::LoopActivateAllSystems {\n", "HO");
    }
    if (!g_bGameSystemsLoopActive) {
        g_bGameSystemsLoopActive = true;
        int nCount = g_vecHostSystems.Count();
        for (int i = 0; i < nCount; ++i) {
            void* pSys = g_vecHostSystems[i].m_pSystem;
            g_vecActiveHostSystems.AddToTail(pSys);
        }
        if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM_HOST, 1)) {
            LoggingSystem_Log(LOG_GAMESYSTEM_HOST, 1, "%s:  } IGameSystem::LoopActivateAllSystems done\n", "HO");
        }
    }
}
