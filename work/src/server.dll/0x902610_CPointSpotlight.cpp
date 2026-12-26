// src: RTTI (.?AVCPointSpotlight@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_spotlight.h);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
//           "materials/sprites/light_glow03.vmat",
//           "materials/sprites/glow_test02.vmat");
//      imp (tier0.dll!Warning, tier0.dll!V_GetFileExtension);
//      reads server_model_point_entity.h read-only.
// Reconstructed Source 2 server CPointSpotlight methods (2 RVAs / 296 B):
//   Precache (0x902610, 177 B), Activate (0x9032f0, 119 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_spotlight.h"

static inline void Spotlight_PrecacheMaterial(CPointSpotlightPrecacheContext* pContext, const char* pszPath) {
    ISpotlightResourceManifest* pManifest = pContext->m_pManifest;
    if (!pManifest) {
        pManifest = g_pSpotlightResourceSystem->m_pDefaultManifest;
    }
    if (!V_GetFileExtension(pszPath)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszPath);
    }
    pManifest->AddResource(pszPath);
}

// server.dll:0x902610 (177 B)
void CPointSpotlight::Precache(CPointSpotlightPrecacheContext* pContext) {
    Server_SpotlightBasePrecache(this, pContext);
    Spotlight_PrecacheMaterial(pContext, "materials/sprites/light_glow03.vmat");
    Spotlight_PrecacheMaterial(pContext, "materials/sprites/glow_test02.vmat");
}

// server.dll:0x9032f0 (119 B)
void CPointSpotlight::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    Server_SpotlightInitCollision(&m_Collision);
    CGameSceneNode* pParentNode = m_pGameSceneNode->m_pParent;
    if (pParentNode && pParentNode->m_pOwner) {
        m_bEfficientSpotlight = false;
        return;
    }
    if (m_bEfficientSpotlight) {
        if (m_bSpotlightOn) {
            CreateEfficientSpotlight();
        }
        Server_SpotlightSetThink(this, nullptr, 0.0f, CPointSpotlightThinkToken{0u}, nullptr);
    }
}
