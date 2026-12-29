// src: RTTI (.?AVCEconItemDefinition@@, .?AVCDACItemDefinition@@ in server.dll:0x9a7030, 242 B, slot 26);
//      callees: PrecacheModelResource (server.dll:0x3ac580), PrecacheParticleFolder (server.dll:0x915e90),
//      CEconItemVisuals::GetNumStyles (server.dll:0x9da120), CAssetModifierContainer::Precache (server.dll:0x9991e0);
//      KV "particle_folder" -> slot 30 GetParticleFolder (+0xf8).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_view_styles.h"
#include "source2/entity_precache_context.h"
#include "source2/shared_engine_helpers_g13.h"

// server.dll:0x9a7030 (242 B across 3 chunks: 0x9a7030, 0x9a7055, 0x9a7095)
void CEconItemDefinition::Precache(CEntityPrecacheContext* pContext) const {
    if (!pContext->m_bPrecacheDependencies) {
        for (int i = 0; i < m_vecPlayerModels.Count(); ++i) {
            PrecacheModelResource(m_vecPlayerModels[i].String(),
                                  reinterpret_cast<IModelResourcePrecacher*>(pContext->m_pManifest));
        }
    }

    const char* pszParticleFolder = GetParticleFolder();
    if (pszParticleFolder && pszParticleFolder[0]) {
        PrecacheParticleFolder(pszParticleFolder,
                               reinterpret_cast<IModelResourcePrecacher*>(pContext->m_pManifest));
    }

    CEconItemVisuals* pVisuals = m_pVisuals;
    if (pVisuals) {
        for (uint8_t i = 0; i < pVisuals->GetNumStyles(); ++i) {
            pVisuals->GetStyleInfo(style_index_t(i))->Precache(pContext);
        }
        pVisuals->m_AssetModifiers.Precache(pContext);
    }
}
