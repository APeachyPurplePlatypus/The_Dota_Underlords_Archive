// src: registered as the render callback of C_EnvProjectedTexture (RTTI, vtable client.dll:0xd9d308 slot 9) at client.dll:0x7f5725
#include "source2/client_env_projected_texture.h"
#include "source2/client_scene_world_lookup.h"

extern bool g_bLevelInitialized; // src: client.dll:0x1131fa9; public SDK cdll_client_int.cpp

int ProjectedTexture_UpdateSceneLight(CProjectedTextureBase& texture, ISceneWorld* pWorld); // src: client.dll:0x7f4bf0 guess: name

// client.dll:0x7f5910 (150 B) guess: name
int EnvProjectedTexture_RenderCallback(C_EnvProjectedTexture* pProjector) {
    if (!g_bLevelInitialized)
        return 1;
    return ProjectedTexture_UpdateSceneLight(*pProjector, GetSceneWorldForGroup(pProjector->m_worldGroupId));
}
