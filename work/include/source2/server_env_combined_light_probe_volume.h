#pragma once
// src: RTTI and schema (server.dll), secondary bases at +0x440 and +0x520.
// The trailing scene pointers and dirty flag follow InputSetBrightness and UpdateOnRemove.
#include "server_entities.h"
#include "client_lightprobe.h"

class CEnvCombinedLightProbeVolume : public CBaseEntity, public CBaseCubemap, public CBaseLightProbeVolume {
public:
    typedef CEnvCombinedLightProbeVolume ThisClass;

    CNetworkVar(uint32_t, m_Color);
    CNetworkVar(float, m_flBrightness);
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hCubemapTexture;
    bool m_bCustomCubemapTexture;
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeTexture;
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightIndicesTexture;
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightScalarsTexture;
    Vector m_vBoxMins;
    Vector m_vBoxMaxs;
    uint64_t m_LightGroups;
    bool m_bMoveable;
    int32_t m_nHandshake;
    int32_t m_nEnvCubeMapArrayIndex;
    int32_t m_nIndoorOutdoorLevel;
    int32_t m_nHmdBrightnessLevel;
    int32_t m_nGgxCubemapBlurAccumulationPassCount;
    bool m_bStartDisabled;
    void* m_pEnvMap;
    void* m_pLightProbeVolume;
    bool m_bDirty;
    CNetworkVar(bool, m_bEnabled);

    void Spawn(const CEntityKeyValues* pKeyValues) override;
};
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_Color) == 0x14e0, "m_Color");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_flBrightness) == 0x14e4, "m_flBrightness");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_bStartDisabled) == 0x1548, "m_bStartDisabled");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_bDirty) == 0x1560, "m_bDirty");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_bEnabled) == 0x1561, "m_bEnabled");
static_assert(sizeof(CEnvCombinedLightProbeVolume) == 0x1568, "CEnvCombinedLightProbeVolume size");
