// src: RTTI (.?AVCDACWorldParticleSystem@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json CDACWorldParticleSystem, sizeof 1864)
//      str "%s (%s) has no particle system name specified!\n" @ 0xe27b98,
//          "Attempted to find unknown particle system \"%s\"\n" @ 0xe8d3b8,
//          "setting.shaderquality" @ 0xd48340
// Reconstructed Source 2 CDACWorldParticleSystem methods (client.dll, 3 RVAs / +650 B):
//   ~CDACWorldParticleSystem scalar deleting dtor (0x632bf0, 283 B),
//   Precache (0x633100, 224 B),
//   OnSpawn (0x6331e0, 143 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_worldparticles.h"

// client.dll:0x632bf0 (283 B, scalar deleting destructor)
CDACWorldParticleSystem::~CDACWorldParticleSystem() {}

static inline void DacWpPrecacheParticle(CDacWpPrecacheContext* pCtx, const char* pszEffect) {
    IDacWpResourcePrecacher* pRes = pCtx->m_pPrecacher;
    if (!pRes) {
        pRes = g_pDacWpEntitySystem->m_pDefaultPrecacher;
    }
    if (!pRes->IsComplete()) {
        if (V_GetFileExtension(pszEffect) || V_GetFileExtension(pszEffect)) {
            pRes->Precache(pszEffect);
        } else {
            Warning("Attempted to find unknown particle system \"%s\"\n", pszEffect);
        }
    }
}

// client.dll:0x633100 (224 B)
void CDACWorldParticleSystem::Precache(CDacWpPrecacheContext* pCtx) {
    DacWpEntityInstance_Precache(this, pCtx);
    if (!m_szEffectName) {
        const char* pszName = m_pEntity->m_name ? m_pEntity->m_name : "";
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("%s (%s) has no particle system name specified!\n", pszClass, pszName);
        return;
    }
    DacWpPrecacheParticle(pCtx, m_szEffectName);
}

// client.dll:0x6331e0 (143 B)
void CDACWorldParticleSystem::OnSpawn(CEntityKeyValues* pKV) {
    DacWpEntityInstance_Spawn(this, pKV);
    this->Spawn(pKV);
    if (m_nType == 2) {
        g_DacWpDynamicSystems.Register(this);
    }
    if (m_nType == 1) {
        StartParticleEffect();
    } else if (m_nType == 2) {
        CDacWpVideoConfigKV* pCfg = g_pDacWpMaterialSystem->GetVideoConfig();
        if (!pCfg || pCfg->GetInt("setting.shaderquality", 1) != 0) {
            StartParticleEffect();
        }
    }
}
