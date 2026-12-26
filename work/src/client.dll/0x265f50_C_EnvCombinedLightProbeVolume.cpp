// src: RTTI (.?AVC_EnvCombinedLightProbeVolume@@, .?AVC_EnvCubemap@@,
//      .?AVCBaseCubemap@@, .?AVCBaseLightProbeVolume@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_lightprobe.h
// Reconstructed Source 2 CBaseLightProbeVolume, CBaseCubemap & C_EnvCubemap methods (4 RVAs in client.dll, +344 B):
//   C_EnvCubemap::UpdateOnRemove (0x26b630, 66 B),
//   C_EnvCubemap::OnCubemapSpawn (0x26b400, 71 B),
//   CBaseLightProbeVolume::CreateLightProbeSceneObject (0x273fc0, 89 B),
//   CBaseCubemap::CreateCubemapSceneObject (0x269600, 118 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_lightprobe.h"

// client.dll:0x273fc0 (89 B)
void* CBaseLightProbeVolume::CreateLightProbeSceneObject(const matrix3x4_t& transform, void* pWorld) {
    CSceneObject* pObj = g_pSceneSystem->CreateLightProbeVolume(static_cast<ISceneWorld*>(pWorld));
    if (pObj) {
        UpdateLightProbeObject(pObj, transform, !m_bStartDisabled);
    }
    return pObj;
}

// client.dll:0x269600 (118 B)
void* CBaseCubemap::CreateCubemapSceneObject(const matrix3x4_t& transform, void* pWorld) {
    if (m_CubemapResource.m_nCubemapIndex == -1) {
        return nullptr;
    }
    void* pObj = CreateCubemapInternal(pWorld);
    if (pWorld) {
        UpdateCubemapObject(pObj, transform, !m_bStartDisabled);
    }
    return pObj;
}

// client.dll:0x26b400 (71 B)
void C_EnvCubemap::OnCubemapSpawn(CEntityKeyValues* pKV) {
    BaseEntityPreSpawn(pKV);
    Spawn(pKV);
    bool bEnabled = !m_bStartDisabled;
    if (m_bEnabled != bEnabled) {
        m_bEnabled = bEnabled;
    }
}

// client.dll:0x26b630 (66 B)
void C_EnvCubemap::UpdateOnRemove() {
    BaseCubemapUpdateOnRemove();
    m_CubemapResource.DestroyResources();
    g_pSceneSystem->DeleteSceneObject(m_pSceneCubemapObj);
    m_pSceneCubemapObj = nullptr;
}
