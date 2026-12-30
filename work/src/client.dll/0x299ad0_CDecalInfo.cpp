// src: client.dll:0x299ad0, CDecalInfo data description at 0x843f10.
#include "source2/client_decal_info.h"
#include "source2/projected_tex_scene_world.h"

CDecalInfo::~CDecalInfo() {
    // Projected decals and lights share scene world slot 19.
    if (m_hProjectedDecal)
        g_pProjectedTexSceneWorld->DestroySceneLight(m_hProjectedDecal);
}
