// game/shared/gamerules.cpp (server build)
// src: RTTI (.?AVCGameRules@@ vtable server.dll:0xf2b2e8, slot 19);
//      str "%s:  CGameRules::CGameRules destructed\n", "SV" (server.dll:0xf27fa0, 0xe26174);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, LoggingSystem_Log;
//      schema CGameRules (sizeof 0x90) via work/include/source2/server_gamerules_system.h -> server_entities.h.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC hoists `g_pGameRules = nullptr` ahead of the vptr store and `mov edi, edx` (server.dll:0x85caf1..0x85caff).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gamerules_system.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

// src: server.dll:0x85cae0 (121 B, scalar deleting dtor, vtable slot 19)
CGameRules::~CGameRules() {
    g_pGameRules = nullptr;
    if (LoggingSystem_IsChannelEnabled(LOG_GAMERULES_SYS, LS_WARNING)) {
        LoggingSystem_Log(LOG_GAMERULES_SYS, LS_WARNING, "%s:  CGameRules::CGameRules destructed\n", "SV");
    }
}
