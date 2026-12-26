// src: RTTI (.?AVCParticleModifier@@ in client.dll:0x8e6270)
// Reconstructed CParticleModifier::Precache.

#include "../../include/source2/client_particle_modifier.h"

void CParticleModifier::Precache(CParticleModPrecacheCtx* pCtx) {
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
