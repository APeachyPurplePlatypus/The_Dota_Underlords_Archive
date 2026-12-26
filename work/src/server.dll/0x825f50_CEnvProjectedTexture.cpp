// src: RTTI (.?AVCEnvProjectedTexture@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_projected_texture.h);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_model_point_entity.h read-only.
// Reconstructed Source 2 server CEnvProjectedTexture method (1 RVA / 116 B):
//   Precache (0x825f50, 116 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_projected_texture.h"

// server.dll:0x825f50 (116 B)
void CEnvProjectedTexture::Precache(CEnvEffectPrecacheContext* pContext) {
    Server_EntityInstancePrecache(this, pContext);
    if (m_SpotlightTextureName[0] != '\0') {
        IEnvEffectResourcePrecacher* pPrecacher = pContext->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pResourceSystemPrecacher->m_pDefaultPrecacher;
        }
        if (!V_GetFileExtension(m_SpotlightTextureName)) {
            Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", m_SpotlightTextureName);
        }
        pPrecacher->PrecacheMaterial(m_SpotlightTextureName);
    }
}
