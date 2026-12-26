// src: RTTI CInfoWorldLayer; schema CInfoWorldLayer (server.dll.json: m_pOutputOnEntitiesSpawned +0x440);
//      FUN_003cdda0 (bound with the layer entity as the spawn-group "entities spawned" callback by
//      server.dll:0x3cdb70, which creates the layer spawn group; str "world_layer").
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/CInfoWorldLayer.h"

// server.dll:0x3cdda0 (95 B); name unknown: runs once the layer's spawn group has spawned its entities.
void FUN_003cdda0(CInfoWorldLayer* pLayer) {
    if (FUN_00b19590(pLayer)) {
        pLayer->m_pOutputOnEntitiesSpawned.FireOutput(pLayer, pLayer);
    }
}
