// src: RTTI (.?AVCGameConfiguration@@, .?AVIGameConfiguration@@,
//            .?AVISource2ClientConfig@@, .?AVISource2ServerConfig@@, .?AVIAppSystem@@
//            in client.dll & server.dll)
//      str "-tickrate" @ 0xd6dc20
// Reconstructed Source 2 CGameConfiguration methods (client.dll & server.dll, 3 RVAs / +2,466 B):
//   Init (client:0x2923e0, 166 B),
//   SetupSimulationRules (client:0x293220 / server:0x3d7140, 1,150 B x2).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/game_configuration.h"

// client.dll:0x2923e0 (166 B)
int32_t CGameConfiguration::Init() {
    BaseInit();
    m_flTickInterval = -1.0f;
    if (CommandLine()->FindParm("-tickrate")) {
        float flRate = static_cast<float>(CommandLine()->ParmValue("-tickrate", 0));
        if (flRate > 10.0f) {
            m_flTickInterval = 1.0f / flRate;
        }
    }
    GameConfigInitHelperB(8, 0);
    if (g_pGameConfigSysA) {
        GameConfigInitHelperA();
    }
    if (g_pGameConfigSysB) {
        GameConfigInitHelperB(0, 0);
    }
    return 1;
}

// client.dll:0x293220 / server.dll:0x3d7140 (1,150 B x2)
void CGameConfiguration::SetupSimulationRules(uint64_t nLoopId, int32_t nUnused3, int32_t nMode) {
    (void)nUnused3;
    g_pGameConfigNetSys->BeginRuleSetup();
    uint32_t nWorldId = g_pGameConfigWorldSys->GetWorldGroupId(nLoopId);
    if (nMode == 0) {
        GameConfigRule_t aRules[] = {
            GameConfigRule_t(2, 1, 0, nLoopId, 0x39u, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x39u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x00u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x1bu, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x1bu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4fu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4fu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4bu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x19u, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x19u, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x1bu, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x00u, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x00u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, nWorldId, 0, 0xd),
        };
        g_pGameConfigNetSys->RegisterRules(0x42a7ed89u, 0, 20, aRules);
    } else {
        GameConfigRule_t aRules[] = {
            GameConfigRule_t(2, 1, 0, nLoopId, 0x39u, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x39u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x51u, nMode, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x1bu, nMode, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x1bu, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x1bu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x00u, nMode, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4fu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4fu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, nWorldId, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4bu, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, 0x4bu, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x51u, 0, 0xd),
            GameConfigRule_t(2, 2, 0, nLoopId, 0x1bu, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x00u, 0, 0xd),
            GameConfigRule_t(2, 4, 0, nLoopId, 0x00u, 0, 0xd),
            GameConfigRule_t(2, 1, 0, nLoopId, nWorldId, 0, 0xd),
        };
        g_pGameConfigNetSys->RegisterRules(0x42a7ed89u, 0, 19, aRules);
    }
}
