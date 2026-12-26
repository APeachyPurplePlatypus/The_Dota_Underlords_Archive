// src: RTTI (.?AVCGameRulesGameSystem@@ in server.dll);
//      str (`"SV"`, `"%s:  CGameRulesGameSystem::GameShutdown uninstalled game rules\n"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      schema (work/schemas/server.dll.json via work/include/source2/server_gamerules_system.h)
// Reconstructed Source 2 server CGameRulesGameSystem method (1 RVA / 132 B):
//   GameShutdown (0x85c590, 132 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamerules_system.h"

// server.dll:0x85c590 (132 B)
void CGameRulesGameSystem::GameShutdown() {
    if (g_pGameRulesLifecycle) {
        g_pGameRulesLifecycle->Shutdown();
        g_pGameRulesLifecycle->OnGameShutdown();
        if (LoggingSystem_IsChannelEnabled(LOG_GAMERULES_SYS, LS_WARNING)) {
            LoggingSystem_Log(
                LOG_GAMERULES_SYS,
                LS_WARNING,
                "%s:  CGameRulesGameSystem::GameShutdown uninstalled game rules\n",
                "SV");
        }
        delete g_pGameRulesLifecycle;
        g_pGameRulesLifecycle = nullptr;
    }
}
