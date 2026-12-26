// src: RTTI (.?AVCEnvScreenOverlay@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_screen_overlay.h);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvScreenOverlay method (1 RVA / 156 B):
//   Precache (0x828350, 156 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_env_screen_overlay.h"

// server.dll:0x828350 (156 B)
void CEnvScreenOverlay::Precache(EnvScreenOverlayDetail::CEntityPrecacheContext* pContext) {
    EnvScreenOverlayDetail::BaseEntityPrecache(this, pContext);
    for (int i = 0; i < 10; ++i) {
        const char* pszOverlay = m_iszOverlayNames[i].m_pString;
        if (pszOverlay) {
            EnvScreenOverlayDetail::IMaterialPrecacher* pPrecacher = pContext->m_pPrecacher;
            if (!pPrecacher) {
                pPrecacher = EnvScreenOverlayDetail::g_pOverlayEntitySystem->m_pDefaultPrecacher;
            }
            if (!V_GetFileExtension(pszOverlay)) {
                Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszOverlay);
            }
            pPrecacher->PrecacheMaterial(pszOverlay);
        }
    }
}
