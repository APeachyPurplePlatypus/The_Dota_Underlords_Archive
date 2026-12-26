// src: RTTI (.?AVCEnvBeam@@, .?AVCBeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_beam.h);
//      str (".vmat", "particles/beams/default_beam.vpcf",
//           "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
//           "Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!_V_strncpy, tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z,
//           tier0.dll!_V_SetExtension, tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvBeam methods (1 RVA / 316 B):
//   Precache (0x82b140, 316 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_beam.h"

namespace {
inline IBeamResourceManifest* GetBeamManifest(CBeamPrecacheContext* pCtx) {
    IBeamResourceManifest* pManifest = pCtx->m_pManifest;
    if (!pManifest) {
        pManifest = g_pBeamSpawnGroupFallback->m_pDefaultManifest;
    }
    return pManifest;
}
} // namespace

// server.dll:0x82b140 (316 B)
void CEnvBeam::Precache(CBeamPrecacheContext* pCtx) {
    char szMaterial[512];
    const char* pszName = m_iszSpriteName ? m_iszSpriteName : "";
    _V_strncpy(szMaterial, pszName, sizeof(szMaterial));
    if (!V_stristr_fast(szMaterial, ".vmat")) {
        _V_SetExtension(szMaterial, ".vmat", sizeof(szMaterial));
    }
    IBeamResourceManifest* pManifest = GetBeamManifest(pCtx);
    if (!V_GetFileExtension(szMaterial)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", szMaterial);
    }
    pManifest->AddResource(szMaterial);
    Server_EntityInstancePrecache(this, pCtx);

    IBeamResourceManifest* pParticleManifest = GetBeamManifest(pCtx);
    if (!pParticleManifest->IsPrecacheIgnored()) {
        const char* pszParticle = "particles/beams/default_beam.vpcf";
        if (!V_GetFileExtension(pszParticle) && !V_GetFileExtension(pszParticle)) {
            Warning("Attempted to find unknown particle system \"%s\"\n", pszParticle);
        } else {
            pParticleManifest->AddResource(pszParticle);
        }
    }
}
