#pragma once
// src: RTTI CEnvProjectedTexture; schema (work/schemas/server.dll.json: CEnvProjectedTexture 0x7a0, base CModelPointEntity 0x638)
// Own copy of the layout up to m_flVolumetricIntensity: the shared header (frozen) types m_bVolumetric as uint32_t,
// the shipped code compares and stores it as a single byte (server.dll:0x825970).
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/server_model_point_entity.h"
#include "w145_netvar.h"

class CEnvProjectedTexture;

class CEnvProjectedTexture : public CModelPointEntity {
public:
    CBaseHandle m_hTargetEntity;        // +0x638
    bool m_bState;                      // +0x63c
    bool m_bAlwaysUpdate;               // +0x63d
    float m_flLightFOV;                 // +0x640
    bool m_bEnableShadows;              // +0x644
    bool m_bSimpleProjection;           // +0x645
    bool m_bLightOnlyTarget;            // +0x646
    bool m_bLightWorld;                 // +0x647
    bool m_bCameraSpace;                // +0x648
    float m_flBrightnessScale;          // +0x64c
    uint32_t m_LightColor;              // +0x650
    float m_flIntensity;                // +0x654
    float m_flLinearAttenuation;        // +0x658
    float m_flQuadraticAttenuation;     // +0x65c
    CNetworkVarBase<bool, CEnvProjectedTexture, 0x660> m_bVolumetric;                 // +0x660
    CNetworkVarBase<float, CEnvProjectedTexture, 0x664> m_flNoiseStrength;            // +0x664
    float m_flFlashlightTime;           // +0x668
    CNetworkVarBase<int32_t, CEnvProjectedTexture, 0x66c> m_nNumPlanes;               // +0x66c
    CNetworkVarBase<float, CEnvProjectedTexture, 0x670> m_flPlaneOffset;              // +0x670
    CNetworkVarBase<float, CEnvProjectedTexture, 0x674> m_flVolumetricIntensity;      // +0x674

    void EnableVolumetrics(bool bVolumetric, float flVolumetricIntensity, float flNoiseStrength, int32_t nNumPlanes, float flPlaneOffset);
};
static_assert(offsetof(CEnvProjectedTexture, m_bVolumetric) == 0x660, "m_bVolumetric");
static_assert(offsetof(CEnvProjectedTexture, m_flVolumetricIntensity) == 0x674, "m_flVolumetricIntensity");
