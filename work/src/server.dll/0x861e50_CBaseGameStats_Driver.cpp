// src: RTTI (.?AVCBaseGameStats_Driver@@ in server.dll, COL off=0x0);
//      str ("CC_ResetGameStats : Server cleared game stats\n");
//      reads entity_common.h read-only.
// Reconstructed Source 2 server CBaseGameStats_Driver methods (3 RVAs / 210 B):
//   ??_G                   (0x85f990, 90 B)
//   LevelShutdownPreEntity (0x861e50, 27 B)
//   CC_ResetGameStats      (0x861f80, 93 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "../../include/source2/server_base_gamestats_driver.h"

// server.dll:0x861e50 (27 B)
void CBaseGameStats_Driver::LevelShutdownPreEntity() {
    FlushStatsToFile();
    BaseGameStatsDriverDetail::g_pBaseGameStats->OnLevelShutdown();
}

// server.dll:0x861f80 (93 B)
void CC_ResetGameStats() {
    int32_t nPlayerIndex = BaseGameStatsDriverDetail::g_nGameStatsCommandClient + 1;
    if (BaseGameStatsDriverDetail::IsGameStatsDedicatedServer() && nPlayerIndex > 0) {
        return;
    }
    if (nPlayerIndex > 1) {
        return;
    }
    BaseGameStatsDriverDetail::g_pBaseGameStats->ClearStats();
    BaseGameStatsDriverDetail::g_pBaseGameStats->InitStats(0);
    BaseGameStatsDriverDetail::g_pBaseGameStats->LogStatsMessage("CC_ResetGameStats : Server cleared game stats\n");
}

// The shipped object (server.dll:0x1283d90, constructed at 0x85f7c0); public Source SDK gamestats.cpp name. It brings the vtable and with it
// the scalar deleting destructor (0x85f990). Its constructor values are not reconstructed.
static CBaseGameStats_Driver CBGSDriver;
