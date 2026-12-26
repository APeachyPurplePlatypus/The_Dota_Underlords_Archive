// src: RTTI (.?AVCEnvScreenEffect@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_screen_effect.h);
//      str ("materials/effects/stun", "materials/effects/introblur",
//           "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvScreenEffect method (1 RVA / 177 B):
//   Precache (0x828a00, 177 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_screen_effect.h"

static inline void PrecacheMaterialPath(CEnvEffectPrecacheContext* pContext, const char* pszPath) {
    IEnvEffectResourcePrecacher* pPrecacher = pContext->m_pPrecacher;
    if (!pPrecacher) {
        pPrecacher = g_pResourceSystemPrecacher->m_pDefaultPrecacher;
    }
    if (!V_GetFileExtension(pszPath)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszPath);
    }
    pPrecacher->PrecacheMaterial(pszPath);
}

// server.dll:0x828a00 (177 B)
void CEnvScreenEffect::Precache(CEnvEffectPrecacheContext* pContext) {
    Server_EntityInstancePrecache(this, pContext);
    PrecacheMaterialPath(pContext, "materials/effects/stun");
    PrecacheMaterialPath(pContext, "materials/effects/introblur");
}
