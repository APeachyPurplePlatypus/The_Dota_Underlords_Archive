#pragma once
// src: RTTI (.?AVCEnvProjectedTexture@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvProjectedTexture 0x7a0 [30 fields], base CModelPointEntity 0x638);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_model_point_entity.h and server_env_screen_effect.h read-only.
// Standalone Source 2 server CEnvProjectedTexture header.

#include <stddef.h>
#include <stdint.h>

#include "server_model_point_entity.h"
#include "server_env_screen_effect.h"

// ---- CEnvProjectedTexture (schema server.dll.json: sizeof 0x7a0, 30 fields, base CModelPointEntity) ----
class CEnvProjectedTexture : public CModelPointEntity {
public:
    CEnvProjectedTexture(); // server.dll:0x825170
    void Precache(CEnvEffectPrecacheContext* pContext); // server.dll:0x825f50 (116 B)

    // src: script binding names in the class description builder server.dll:0x439780 (#func strings; parameter
    //      names from the bound name lists)
    void ScriptSetLinearAttenuation(float flAtten);     // server.dll:0x825830
    void ScriptSetQuadraticAttenuation(float flAtten);  // server.dll:0x825880
    void ScriptSetNearZ(float flRange);                 // server.dll:0x8258d0
    void ScriptSetFarZ(float flRange);                  // server.dll:0x825920
    void ScriptSetVolumetrics(bool bOn, float flIntensity, float flNoise, int nPlanes, float flPlaneOffset); // server.dll:0x825970

    CBaseHandle m_hTargetEntity;        // +0x638
    bool m_bState;                      // +0x63c
    bool m_bAlwaysUpdate;               // +0x63d
    float m_flLightFOV;                 // +0x640
    bool m_bEnableShadows;              // +0x644
    bool m_bSimpleProjection;           // +0x645
    bool m_bLightOnlyTarget;            // +0x646
    bool m_bLightWorld;                 // +0x647
    uint32_t m_bCameraSpace;            // +0x648
    float m_flBrightnessScale;          // +0x64c
    uint32_t m_LightColor;              // +0x650
    float m_flIntensity;                // +0x654
    float m_flLinearAttenuation;        // +0x658
    float m_flQuadraticAttenuation;     // +0x65c
    uint32_t m_bVolumetric;             // +0x660
    float m_flNoiseStrength;            // +0x664
    float m_flFlashlightTime;           // +0x668
    int32_t m_nNumPlanes;               // +0x66c
    float m_flPlaneOffset;              // +0x670
    float m_flVolumetricIntensity;      // +0x674
    float m_flColorTransitionTime;      // +0x678
    float m_flAmbient;                  // +0x67c
    char m_SpotlightTextureName[260];   // +0x680..+0x784
    int32_t m_nSpotlightTextureFrame;   // +0x784
    int32_t m_nShadowQuality;           // +0x788
    float m_flNearZ;                    // +0x78c
    float m_flFarZ;                     // +0x790
    float m_flProjectionSize;           // +0x794
    float m_flRotation;                 // +0x798
    uint32_t m_bFlipHorizontal;         // +0x79c
};
static_assert(offsetof(CEnvProjectedTexture, m_hTargetEntity) == 0x638, "CEnvProjectedTexture::m_hTargetEntity");
static_assert(offsetof(CEnvProjectedTexture, m_bState) == 0x63c, "CEnvProjectedTexture::m_bState");
static_assert(offsetof(CEnvProjectedTexture, m_bAlwaysUpdate) == 0x63d, "CEnvProjectedTexture::m_bAlwaysUpdate");
static_assert(offsetof(CEnvProjectedTexture, m_SpotlightTextureName) == 0x680, "CEnvProjectedTexture::m_SpotlightTextureName");
static_assert(offsetof(CEnvProjectedTexture, m_bFlipHorizontal) == 0x79c, "CEnvProjectedTexture::m_bFlipHorizontal");
static_assert(sizeof(CEnvProjectedTexture) == 0x7a0, "CEnvProjectedTexture size");
