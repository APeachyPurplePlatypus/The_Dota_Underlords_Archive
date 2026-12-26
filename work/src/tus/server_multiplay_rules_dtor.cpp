// game/shared/multiplay_gamerules.cpp (server build)
// src: RTTI (.?AVCMultiplayRules@@ vtable server.dll:0xf4f9c8, .?AVCGameRules@@ vtable server.dll:0xf2b2e8,
//            .?AVCMemZeroOnNew@@ base at +0x90);
//      str "%s:  CGameRules::CGameRules destructed\n", "SV" (server.dll:0xf27fa0, 0xe26174);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, LoggingSystem_Log, g_pMemAlloc;
//      schema CGameRules (0x90) and CMultiplayRules (0xc8) via source2/server_gamerules_system.h -> server_entities.h.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC inlines CGameRules::~CGameRules() and hoists `mov ecx, [LOG_GAMERULES_SYS]` before the CGameRules vptr store (server.dll:0x899491).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gamerules_system.h"

// src: server.dll:0x85cae0 (inlined into CMultiplayRules::??_G under /GL)
CGameRules::~CGameRules() {
    g_pGameRules = nullptr;
    if (LoggingSystem_IsChannelEnabled(LOG_GAMERULES_SYS, LS_WARNING)) {
        LoggingSystem_Log(LOG_GAMERULES_SYS, LS_WARNING, "%s:  CGameRules::CGameRules destructed\n", "SV");
    }
}

// src: server.dll:0x899460 (194 B, scalar deleting dtor, vtable slot 19)
CMultiplayRules::~CMultiplayRules() {}
