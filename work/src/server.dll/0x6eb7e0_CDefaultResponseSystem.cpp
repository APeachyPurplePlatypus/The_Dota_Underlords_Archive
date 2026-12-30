// src: RTTI (.?AVCDefaultResponseSystem@@ in server.dll, COL off=0x0);
//      str ("-rr_allow_reload", "scripts/talker/response_rules.txt", "GAME",
//           "CDefaultResponseSystem::Init() was called twice! Deleting old system at @%p\n",
//           "We have %d instanced response systems, an obsolete feature not supported by RR2.\n");
//      imp (tier0.dll!CommandLine, tier0.dll!Warning).
// Reconstructed Source 2 server CDefaultResponseSystem methods:
//   Shutdown (server.dll:0x6eb780, 86 B)
//   GameInit (server.dll:0x6eb7e0, 661 B)
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>
#include "source2/server_default_response_system.h"

// server.dll:0x6eb780 (86 B)
void CDefaultResponseSystem::Shutdown() {
    if (m_pCachedResponseSystem) {
        m_pCachedResponseSystem->Release();
        m_pCachedResponseSystem = nullptr;
    }
}

// server.dll:0x6eb7e0 (661 B)
void CDefaultResponseSystem::GameInit(const EventGameInit_t& msg) {
    (void)msg;
    if (g_pLoopModeGameSharedState->IsPaused()) {
        g_DeferredGameInitSystems.AddToTail(this);
        return;
    }

    char szFullPath[260];
    if (filesystem->RelativePathToFullPath("scripts/talker/response_rules.txt", "GAME", szFullPath, sizeof(szFullPath))) {
        if (m_pCachedResponseSystem && strcmp(m_strScriptFile.Get(), szFullPath) == 0) {
            m_pResponseSystem = m_pCachedResponseSystem;
            m_pCachedResponseSystem = nullptr;
        } else {
            if (m_pCachedResponseSystem) {
                m_pCachedResponseSystem->Release();
                m_pCachedResponseSystem = nullptr;
            }
            if (CommandLine()->HasParm("-rr_allow_reload")) {
                m_pResponseSystem = g_pResponseSystemHost->LoadResponseSystem("scripts/talker/response_rules.txt", nullptr);
            } else {
                m_pResponseSystem = g_pResponseSystemHost->LoadResponseSystem("scripts/talker/response_rules.txt", nullptr);
            }
            m_strScriptFile = szFullPath;
        }
    }

    if (m_pResponseLogger) {
        m_pResponseLogger->ResponseWarning(
            "CDefaultResponseSystem::Init() was called twice! Deleting old system at @%p\n",
            m_pResponseLogger);
        delete m_pResponseLogger;
        m_pResponseLogger = nullptr;
    }

    if (m_InstancedSystems.Count() > 0) {
        Warning("We have %d instanced response systems, an obsolete feature not supported by RR2.\n",
                m_InstancedSystems.Count() > 0);
    }

    if (!g_pLoopModeGameSharedState->IsSinglePlayer()) {
        m_pResponseSystem->ResetResponseGroups();
    }
}
