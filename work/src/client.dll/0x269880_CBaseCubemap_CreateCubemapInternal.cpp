// src: str "-no_environment_maps", "WorldRenderer", "EnvironmentMaps"; called by CBaseCubemap::CreateCubemapSceneObject (client.dll:0x269600).
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/client_lightprobe.h"
#include "source2/interfaces/iapplication.h"
#include "source2/interfaces/irenderdevice.h"
#include "source2/mathlib/lightdesc.h"
#include "source2/tier0_commandline.h"
#include "source2/tier1/keyvalues.h"

// guess: name; the same feature is asked for at client.dll:0x2698b0 only
static const uint32_t k_nRenderFeatureCubemapArrays = 0xc12dae9c;

// guess: name
static inline bool AreEnvironmentMapsEnabled() {
    if (!g_pRenderDevice || !g_pRenderDevice->GetFeatureValue(k_nRenderFeatureCubemapArrays)) {
        return false;
    }
    if (CommandLine()->CheckParm("-no_environment_maps")) {
        return false;
    }
    if (!g_pApplication) {
        return false;
    }
    KeyValues* pGameInfo = static_cast<KeyValues*>(g_pApplication->GetAppSystemInterface());
    if (!pGameInfo) {
        return false;
    }
    KeyValues* pWorldRenderer = pGameInfo->FindKey("WorldRenderer");
    return pWorldRenderer && pWorldRenderer->GetInt("EnvironmentMaps");
}

// client.dll:0x269880 (536 B)
void* CBaseCubemap::CreateCubemapInternal(void* pWorld) {
    if (!AreEnvironmentMapsEnabled()) {
        return nullptr;
    }
    LightDesc_t desc;
    desc.m_Position = vec3_origin;
    desc.m_Range = m_flInfluenceRadius;
    desc.m_Type = MATERIAL_LIGHT_ENV_PROBE;
    desc.m_nCubemapIndex = m_CubemapResource.m_nCubemapIndex;
    desc.RecalculateDerivedValues(0.001f);
    return g_pSceneSystem->CreateLight(&desc, static_cast<ISceneWorld*>(pWorld), 0);
}
