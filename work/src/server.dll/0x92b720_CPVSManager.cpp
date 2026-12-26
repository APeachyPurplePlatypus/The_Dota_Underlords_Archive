// src: RTTI - CPVSManager, server.dll slot 0 (0x92b720).
// src: guess - resolve an unspecified world to the default spawn group before querying engine PVS.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_pvs_manager.h"
#include "source2/server_world_gamesystem.h"
#include "source2/server_achievements.h"

IPVS* CPVSManager::GetPVS(uint32_t nWorldId) {
    uint32_t hGroup = nWorldId != UINT32_MAX ? nWorldId : 0;
    if (!hGroup)
        hGroup = g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle();
    return g_pEngineServerAch->GetPVS(hGroup);
}
