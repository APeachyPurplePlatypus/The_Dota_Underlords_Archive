// src: RTTI (.?AVC_DAC_Banner@@, .?AVC_DynamicProp@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_dac_banner.h
// Reconstructed Source 2 C_DAC_Banner methods (2 RVAs in client.dll, +313 B):
//   C_DAC_Banner::UpdateOnRemove (0x609860, 170 B),
//   C_DAC_Banner::ScheduleBannerThink (0x60a0d0, 143 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_banner.h"

// client.dll:0x609860 (170 B)
void C_DAC_Banner::UpdateOnRemove() {
    C_DynamicProp::UpdateOnRemove();
    for (int32_t nEffect : m_vecParticlesA) {
        g_pBannerParticleMgr->DestroyParticleEffect(nEffect, true);
    }
    m_vecParticlesA.RemoveAll();

    for (int32_t nEffect : m_vecParticlesB) {
        g_pBannerParticleMgr->DestroyParticleEffect(nEffect, false);
    }
    --g_nActiveBannerCount;
    m_vecParticlesB.RemoveAll();
}

// client.dll:0x60a0d0 (143 B)
void C_DAC_Banner::ScheduleBannerThink() {
    CBannerGlobals* pGlobals = g_pBannerGlobals;
    m_bDirty = true;
    float flCurTime;
    if (!pGlobals) {
        flCurTime = 0.0f;
    } else {
        if (!pGlobals->m_bAllowCurtimeAccess && !pGlobals->m_bInSimulation && pGlobals->m_pfnAccessCheck) {
            pGlobals->m_pfnAccessCheck(1);
        }
        flCurTime = pGlobals->curtime;
    }
    g_BannerThinkSystem.SetNextThink(GetEntityHandle(), 0, &BannerDefaultThinkThunk, flCurTime + 0.25f);
}
