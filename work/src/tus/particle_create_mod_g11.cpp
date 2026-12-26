// src: RTTI (.?AVCParticleCreateModifier@@ in server.dll & client.dll);
//      imp:tier0.dll!V_GetFileExtension, imp:tier0.dll!Warning;
//      str "Attempted to find unknown particle system \"%s\"\n" @ server.dll:0xf64ea8;
//      disasm server.dll:0x999e80 / client.dll:0x8e6300 (161 B / 4ch x 2 = 8 open rows, exact-refs).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/particle_create_mod_g11.h"

void CParticleCreateModifier::Precache(CParticlePrecacheContext* pCtx) {
    if (m_bFakeParticleSystem) {
        return;
    }
    const char* pszName = m_pszParticle ? m_pszParticle : "";
    IParticlePrecacheTarget* pTarget = pCtx->m_pTarget;
    if (!pTarget) {
        pTarget = g_pParticlePrecacheEntitySystem->m_pDefaultTarget;
    }
    if (pTarget->IsPrecacheSuppressed()) {
        return;
    }
    if (!V_GetFileExtension(pszName) && !V_GetFileExtension(pszName)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszName);
        return;
    }
    pTarget->PrecacheResource(pszName);
}
