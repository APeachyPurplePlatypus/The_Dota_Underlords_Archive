// src: host/gamesystem2_hosthook.cpp (`host.dll:0x1e6080`, `0x1e60c0`, `0x1e6370` — CGameSystem2HostHook)
// Reconstructed Source 2 Translation Unit: host/gamesystem2_hosthook.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/host_systems.h"

int CGameSystem2HostHook::Init() { // src: host.dll:0x1e6080 (57B)
    if (g_pConfigValueRegistryHost) {
        HookUpConfigValuesHost();
    }
    if (g_pCVarHost) {
        ConVar_RegisterHost(0, nullptr);
    }
    return InitAllGameSystemsHost() ? 1 : 0;
}

void CGameSystem2HostHook::Shutdown() { // src: host.dll:0x1e60c0 (95B)
    ShutdownGameSystemEventDispatcher(&g_GameSystemEventDispatcher);
    for (int i = g_nRegisteredGameSystems - 1; i >= 0; --i) {
        uint16_t nSlot = g_pGameSystemShutdownOrder[i];
        g_pGameSystemSlots[nSlot].m_pSystem->Shutdown();
    }
    if (g_pCVarHost) {
        ConVar_UnregisterHost();
    }
}

void CGameSystem2HostHook::LoopDeactivate() { // src: host.dll:0x1e6370 (144B)
    if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM_HOST, 1)) {
        LoggingSystem_Log(LOG_GAMESYSTEM_HOST, 1, "%s:  IGameSystem::LoopDeactivateAllSystems {\n", "HO");
    }
    if (g_bGameSystemsLoopActive) {
        g_bGameSystemsLoopActive = false;
        g_nGameSystemsLoopCount = 0;
    }
    if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM_HOST, 1)) {
        LoggingSystem_Log(LOG_GAMESYSTEM_HOST, 1, "%s:  } IGameSystem::LoopDeactivateAllSystems done\n", "HO");
    }
}
