// src: RTTI (.?AVCNPCMaterialOverrideModifier@@ in client.dll:0x8e6820)
// Reconstructed CNPCMaterialOverrideModifier::Precache.

#include "../../include/source2/client_npc_material_override_modifier.h"

void CNPCMaterialOverrideModifier::Precache(CParticleModPrecacheCtx* pCtx) {
    const char* pszPath = m_pszMaterialPath ? m_pszMaterialPath : "";
    IParticlePrecacheSink* pSink = pCtx->m_pSink;
    if (!pSink) {
        pSink = g_pParticleModEntitySystem->m_pDefaultSink;
    }
    if (!V_GetFileExtension(pszPath)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszPath);
    }
    pSink->AddParticleResource(pszPath);
}
