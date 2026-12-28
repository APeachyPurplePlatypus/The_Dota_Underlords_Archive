// src: RTTI (.?AVC_EnvCubemapFog@@ in client.dll, vtable 0xd5c5b8 slots 8 & 10: client.dll:0x2728c0, 0x2729f0);
//      g_pCubemapFogManager (client.dll:0x1161e58).
// Reconstructed C_EnvCubemapFog::PostDataUpdate (0x2728c0, 291 B chain) and UpdateOnRemove (0x2729f0, 119 B).

#include "source2/client_env_cubemap_fog.h"

// client.dll:0x2728c0 (85 B head, 291 B 6-chunk chain)
void C_EnvCubemapFog::PostDataUpdate(DataUpdateType_t updateType) {
    CubemapFog_BaseEntityPostDataUpdate(this, updateType);
    if (updateType == DATA_UPDATE_CREATED && g_pCubemapFogManager) {
        g_pCubemapFogManager->AddFogEntity(this);
    }
}

// client.dll:0x2729f0 (119 B)
void C_EnvCubemapFog::UpdateOnRemove() {
    C_BaseEntity::UpdateOnRemove();
    if (g_pCubemapFogManager) {
        g_pCubemapFogManager->RemoveFogEntity(this);
    }
}
