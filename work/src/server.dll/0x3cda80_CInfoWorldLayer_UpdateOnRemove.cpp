#include "include/CInfoWorldLayer.h"
#include "include/entity_update_on_remove.h"
#include "source2/server_achievements.h"

// src: guess - server.dll:0x3cda80 calls CBaseEntity::UpdateOnRemove and releases the layer spawn group.
void CInfoWorldLayer::UpdateOnRemove() {
    BaseEntity_UpdateOnRemove(this);
    if (FUN_00b19590(this) && m_hLayerSpawnGroup) {
        g_pEngineServerAch->UnloadSpawnGroup(m_hLayerSpawnGroup, 0);
        m_hLayerSpawnGroup = 0;
    }
}
