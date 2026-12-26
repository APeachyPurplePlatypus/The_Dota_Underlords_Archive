// src: RTTI CInfoWorldLayer; schema CInfoWorldLayer m_pOutputOnEntitiesSpawned +0x4d8; bound as the spawn group's "entities
//      spawned" callback by client.dll:0x28d040; twin of server.dll:0x3cdda0
#include "../../include/source2/client_info_world_layer.h"

// client.dll:0x28d280 (95 B) guess: name; runs once the layer's spawn group has spawned its entities.
void WorldLayer_OnEntitiesSpawned(CInfoWorldLayer* pLayer) {
    if (pLayer->IsEntityInterpolating()) {
        pLayer->m_pOutputOnEntitiesSpawned.FireOutput(pLayer, pLayer);
    }
}
