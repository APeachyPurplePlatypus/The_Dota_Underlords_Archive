// src: RTTI (.?AVCPortraitBackgroundParticleModifier@@ in client.dll:0x8e6510)
// Reconstructed CPortraitBackgroundParticleModifier::Precache.

#include "../../include/source2/client_portrait_bg_particle_modifier.h"

void CPortraitBackgroundParticleModifier::Precache(CParticleModPrecacheCtx* pCtx) {
    const char* pszName = m_pszParticleName ? m_pszParticleName : "";
    IParticlePrecacheSink* pSink = pCtx->m_pSink;
    if (!pSink) {
        pSink = g_pParticleModEntitySystem->m_pDefaultSink;
    }
    if (pSink->BIsDisabled()) {
        return;
    }
    if (!V_GetFileExtension(pszName) && !V_GetFileExtension(pszName)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszName);
        return;
    }
    pSink->AddParticleResource(pszName);
}
