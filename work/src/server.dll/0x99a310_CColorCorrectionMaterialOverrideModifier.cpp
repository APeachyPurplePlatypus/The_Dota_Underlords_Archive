// src: RTTI (.?AVCColorCorrectionMaterialOverrideModifier@@ in server.dll, COL off=0x0);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads entity_common.h read-only.
// Reconstructed Source 2 server CColorCorrectionMaterialOverrideModifier::Precache (server.dll:0x99a310, 101 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_color_correction_mat_mod.h"

// server.dll:0x99a310 (101 B)
void CColorCorrectionMaterialOverrideModifier::Precache(ColorCorrMatModDetail::CColorCorrPrecacheContext* pCtx) {
    const char* pszPath = m_pszMaterialPath ? m_pszMaterialPath : "";
    ColorCorrMatModDetail::IMaterialPrecacheSink* pSink = pCtx->m_pPrecacheSink;
    if (!pSink) {
        pSink = ColorCorrMatModDetail::g_pColorCorrEntitySystem->m_pDefaultSink;
    }
    if (!V_GetFileExtension(pszPath)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszPath);
    }
    pSink->PrecacheMaterial(pszPath);
}
