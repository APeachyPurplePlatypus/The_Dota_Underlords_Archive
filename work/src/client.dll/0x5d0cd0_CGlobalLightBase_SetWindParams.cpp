// src: schema (CGlobalLightBase: m_hEnvWind +0x4f8; CLightInfoBase: m_windAngle..m_flGustDirChange;
//      C_EnvWind +0x4d8 m_EnvWindShared; C_CEnvWindShared: m_iMinWind..m_iInitialWindDir)
//      RTTI (.?AVCGlobalLightBase@@, .?AVC_EnvWind@@)
//      guess - CGlobalLightBase::SetWindParams (client.dll:0x5d0cd0, 677 B)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "include/w193_entity_lookup.h"
#include "source2/client_global_light_cb.h"
#include "source2/client_networkvar.h"
#include "source2/itoolobject.h"

extern bool operator!=(const QAngle& a, const QAngle& b); // src: client.dll:0x090880

struct GlobalLightWindParams_t {
    QAngle m_windAngle;       // +0x00
    float m_flWindAmount;     // +0x0c
    float m_flMinWind;        // +0x10
    float m_flMaxWind;        // +0x14
    float m_flMinGust;        // +0x18
    float m_flMaxGust;        // +0x1c
    float m_flMinGustDelay;   // +0x20
    float m_flMaxGustDelay;   // +0x24
    float m_flGustDuration;   // +0x28
    float m_flGustDirChange;  // +0x2c

    bool operator!=(const GlobalLightWindParams_t& other) const {
        return m_windAngle != other.m_windAngle
            || m_flWindAmount != other.m_flWindAmount
            || m_flMinWind != other.m_flMinWind
            || m_flMaxWind != other.m_flMaxWind
            || m_flMinGust != other.m_flMinGust
            || m_flMaxGust != other.m_flMaxGust
            || m_flMinGustDelay != other.m_flMinGustDelay
            || m_flMaxGustDelay != other.m_flMaxGustDelay
            || m_flGustDuration != other.m_flGustDuration
            || m_flGustDirChange != other.m_flGustDirChange;
    }
};
static_assert(sizeof(GlobalLightWindParams_t) == 0x30, "GlobalLightWindParams_t size");

struct GlobalLightSkyboxParams_t {
    QAngle m_skyboxAngle;                 // +0x00
    float m_flSkyboxUnused0c;             // +0x0c
    void* m_hSkyboxMaterial;              // +0x10
    Color m_vSkyboxTintColor;             // +0x18
    uint8_t m_nSkyboxFogType;             // +0x1c
    uint8_t m_nSkyboxAlign1d;             // +0x1d
    uint16_t m_nSkyboxAlign1e;            // +0x1e
    float m_flSkyboxAngularFogMaxEnd;     // +0x20
    float m_flSkyboxAngularFogMaxStart;   // +0x24
    float m_flSkyboxAngularFogMinStart;   // +0x28
    float m_flSkyboxAngularFogMinEnd;     // +0x2c
};
static_assert(sizeof(GlobalLightSkyboxParams_t) == 0x30, "GlobalLightSkyboxParams_t size");

struct GlobalLightFogParams_t {
    Vector m_vAngularParams;              // +0x00
    float m_flAngularParamW;              // +0x0c
    Color m_vHeightFogColor;              // +0x10
    float m_flFogMaxZ;                    // +0x14
    float m_flFogDensity;                 // +0x18
    float m_flFogFalloff;                 // +0x1c
    void* m_hFogTexture0;                 // +0x20
    float m_flFogLayer0Rotation;          // +0x28
    float m_flFogLayer0Scale;             // +0x2c
    float m_flFogLayer0ScrollU;           // +0x30
    float m_flFogLayer0ScrollV;           // +0x34
    void* m_hFogTexture1;                 // +0x38
    float m_flFogLayer1Rotation;          // +0x40
    float m_flFogLayer1Scale;             // +0x44
    void* m_hFogTextureOpacity;           // +0x48
    float m_flFogLayer1ScrollU;           // +0x50
    float m_flFogLayer1ScrollV;           // +0x54
    float m_flFogExclusionInnerRadius;    // +0x58
    float m_flFogExclusionHeightBias;     // +0x5c
    Vector m_vFogColor;                   // +0x60
    float m_flFogStart;                   // +0x6c
    float m_flFogEnd;                     // +0x70
    float m_flHeightFogValue;             // +0x74
    float m_flInspectorViewFogColor;      // +0x78
    float m_flFogUnused7c;                // +0x7c
};
static_assert(sizeof(GlobalLightFogParams_t) == 0x80, "GlobalLightFogParams_t size");

struct GlobalLightWaterCausticsParams_t {
    void* m_hWaterFlowMapTexture;         // +0x00
    void* m_hFogFlowMapTexture;           // +0x08
    float m_flCausticSpeedScale;          // +0x10
    float m_flCausticAmplitudeScale;      // +0x14
    float m_flCausticParam18;             // +0x18
    float m_flCausticParam1c;             // +0x1c
};
static_assert(sizeof(GlobalLightWaterCausticsParams_t) == 0x20, "GlobalLightWaterCausticsParams_t size");

class C_CEnvWindShared {
public:
    virtual ~C_CEnvWindShared();                  // +0x00
    float m_flStartTime;                          // +0x08
    int32_t m_iWindSeed;                          // +0x0c
    CNetworkVarBase<uint16_t> m_iMinWind;         // +0x10
    CNetworkVarBase<uint16_t> m_iMaxWind;         // +0x12
    int32_t m_windRadius;                         // +0x14
    CNetworkVarBase<uint16_t> m_iMinGust;         // +0x18
    CNetworkVarBase<uint16_t> m_iMaxGust;         // +0x1a
    CNetworkVarBase<float> m_flMinGustDelay;      // +0x1c
    CNetworkVarBase<float> m_flMaxGustDelay;      // +0x20
    CNetworkVarBase<float> m_flGustDuration;      // +0x24
    CNetworkVarBase<uint16_t> m_iGustDirChange;   // +0x28
    uint16_t m_nAlign2a;                          // +0x2a
    Vector m_location;                            // +0x2c
    int32_t m_iszGustSound;                       // +0x38
    int32_t m_iWindDir;                           // +0x3c
    float m_flWindSpeed;                          // +0x40
    Vector m_currentWindVector;                   // +0x44
    Vector m_CurrentSwayVector;                   // +0x50
    Vector m_PrevSwayVector;                      // +0x5c
    CNetworkVarBase<uint16_t> m_iInitialWindDir;  // +0x68
    uint16_t m_nAlign6a;                          // +0x6a
    float m_flInitialWindSpeed;                   // +0x6c
};
static_assert(offsetof(C_CEnvWindShared, m_iMinWind) == 0x10, "m_iMinWind");
static_assert(offsetof(C_CEnvWindShared, m_iMaxWind) == 0x12, "m_iMaxWind");
static_assert(offsetof(C_CEnvWindShared, m_iMinGust) == 0x18, "m_iMinGust");
static_assert(offsetof(C_CEnvWindShared, m_iMaxGust) == 0x1a, "m_iMaxGust");
static_assert(offsetof(C_CEnvWindShared, m_flMinGustDelay) == 0x1c, "m_flMinGustDelay");
static_assert(offsetof(C_CEnvWindShared, m_flMaxGustDelay) == 0x20, "m_flMaxGustDelay");
static_assert(offsetof(C_CEnvWindShared, m_flGustDuration) == 0x24, "m_flGustDuration");
static_assert(offsetof(C_CEnvWindShared, m_iGustDirChange) == 0x28, "m_iGustDirChange");
static_assert(offsetof(C_CEnvWindShared, m_iWindDir) == 0x3c, "m_iWindDir");
static_assert(offsetof(C_CEnvWindShared, m_iInitialWindDir) == 0x68, "m_iInitialWindDir");

class C_EnvWind : public C_BaseEntity {
public:
    C_CEnvWindShared m_EnvWindShared; // +0x04d8
};
static_assert(offsetof(C_EnvWind, m_EnvWindShared) == 0x4d8, "C_EnvWind::m_EnvWindShared");

class CGlobalLightBase : public IToolObject {
public:
    void* m_pOwnerEntity;                          // +0x0008
    bool m_bSpotLight;                             // +0x0010
    uint8_t m_bAlign11;                            // +0x0011
    uint16_t m_nAlign12;                           // +0x0012
    Vector m_SpotLightOrigin;                      // +0x0014
    QAngle m_SpotLightAngles;                      // +0x0020
    Vector m_ShadowDirection;                      // +0x002c
    Vector m_AmbientDirection;                     // +0x0038
    Vector m_SpecularDirection;                    // +0x0044
    Vector m_InspectorSpecularDirection;           // +0x0050
    float m_flSpecularPower;                       // +0x005c
    float m_flSpecularIndependence;                // +0x0060
    Color m_SpecularColor;                         // +0x0064
    bool m_bStartDisabled;                         // +0x0068
    bool m_bEnabled;                               // +0x0069
    Color m_LightColor;                            // +0x006a
    Color m_HeroLightColor;                        // +0x006e
    Color m_AOGradientBottomColor;                 // +0x0072
    bool m_bEnableRainFx;                          // +0x0076
    Color m_AmbientColor1;                         // +0x0077
    Color m_AmbientColor2;                         // +0x007b
    Color m_AmbientColor3;                         // +0x007f
    uint8_t m_nAlign83;                            // +0x0083
    float m_flSunDistance;                         // +0x0084
    float m_flFOV;                                 // +0x0088
    float m_flNearZ;                               // +0x008c
    float m_flFarZ;                                // +0x0090
    bool m_bEnableShadows;                         // +0x0094
    bool m_bOldEnableShadows;                      // +0x0095
    bool m_bBackgroundClearNotRequired;            // +0x0096
    uint8_t m_nAlign97;                            // +0x0097
    float m_flCloudScale;                          // +0x0098
    float m_flCloud1Speed;                         // +0x009c
    float m_flCloud1Direction;                     // +0x00a0
    float m_flCloud2Speed;                         // +0x00a4
    float m_flCloud2Direction;                     // +0x00a8
    float m_flAmbientScale1;                       // +0x00ac
    float m_flAmbientScale2;                       // +0x00b0
    float m_flGroundScale;                         // +0x00b4
    float m_flLightScale;                          // +0x00b8
    float m_flHeroLightScale;                      // +0x00bc
    float m_flRainInnerRadius;                     // +0x00c0
    float m_flRainOuterRadius;                     // +0x00c4
    float m_flRainInnerAmount;                     // +0x00c8
    float m_flFoWDarkness;                         // +0x00cc
    bool m_bEnableSeparateSkyboxFog;               // +0x00d0
    uint8_t m_nAlignD1;                            // +0x00d1
    uint16_t m_nAlignD2;                           // +0x00d2
    Vector m_vFowColor;                            // +0x00d4
    Vector m_ViewOrigin;                           // +0x00e0
    QAngle m_ViewAngles;                           // +0x00ec
    float m_flViewFoV;                             // +0x00f8
    Vector m_WorldPoints[8];                       // +0x00fc
    uint32_t m_nAlign15c;                          // +0x015c
    GlobalLightDesc_t m_LightDesc;                 // +0x0160..+0x0398
    Vector m_vShadowBoundsMin;                     // +0x0398
    Vector m_vShadowBoundsMax;                     // +0x03a4
    const char* m_pszLightCookieName;              // +0x03b0
    void* m_pSceneLightObject;                     // +0x03b8
    void* m_pSceneWorld;                           // +0x03c0
    void* m_pToolSceneWorld;                       // +0x03c8
    GlobalLightWindParams_t m_WindParams;          // +0x03d0
    GlobalLightSkyboxParams_t m_SkyboxParams;      // +0x0400
    GlobalLightFogParams_t m_FogParams;            // +0x0430
    GlobalLightWaterCausticsParams_t m_WaterParams;// +0x04b0
    void* m_hColorWarp;                            // +0x04d0
    void* m_hColorWarpPrev;                        // +0x04d8
    float m_flColorWarpBlend;                      // +0x04e0
    float m_flAmbientShadowAmount;                 // +0x04e4
    float m_vFogOffsetLayer0[2];                   // +0x04e8
    float m_vFogOffsetLayer1[2];                   // +0x04f0
    CBaseHandle m_hEnvWind;                        // +0x04f8
    CBaseHandle m_hEnvSky;                         // +0x04fc

    void SetWindParams(const GlobalLightWindParams_t& params, bool bForce);
};
static_assert(offsetof(CGlobalLightBase, m_LightColor) == 0x6a, "m_LightColor");
static_assert(offsetof(CGlobalLightBase, m_flViewFoV) == 0xf8, "m_flViewFoV");
static_assert(offsetof(CGlobalLightBase, m_WindParams) == 0x3d0, "m_WindParams");
static_assert(offsetof(CGlobalLightBase, m_SkyboxParams) == 0x400, "m_SkyboxParams");
static_assert(offsetof(CGlobalLightBase, m_flAmbientShadowAmount) == 0x4e4, "m_flAmbientShadowAmount");
static_assert(offsetof(CGlobalLightBase, m_hEnvWind) == 0x4f8, "m_hEnvWind");

void CGlobalLightBase::SetWindParams(const GlobalLightWindParams_t& params, bool bForce) {
    if (m_WindParams != params || bForce) {
        m_WindParams = params;

        C_EnvWind* pWind = static_cast<C_EnvWind*>(EntityFromHandle(m_hEnvWind));
        if (pWind) {
            pWind->m_EnvWindShared.m_iMinWind = static_cast<uint16_t>(params.m_flWindAmount * params.m_flMinWind);
            pWind->m_EnvWindShared.m_iMaxWind = static_cast<uint16_t>(params.m_flWindAmount * params.m_flMaxWind);
            pWind->m_EnvWindShared.m_iMinGust = static_cast<uint16_t>(params.m_flWindAmount * params.m_flMinGust);
            pWind->m_EnvWindShared.m_iMaxGust = static_cast<uint16_t>(params.m_flWindAmount * params.m_flMaxGust);
            pWind->m_EnvWindShared.m_flMinGustDelay = params.m_flMinGustDelay;
            pWind->m_EnvWindShared.m_flMaxGustDelay = params.m_flMaxGustDelay;
            pWind->m_EnvWindShared.m_flGustDuration = params.m_flGustDuration;
            pWind->m_EnvWindShared.m_iGustDirChange = static_cast<uint16_t>(params.m_flGustDirChange);
            pWind->m_EnvWindShared.m_iWindDir = (pWind->m_EnvWindShared.m_iInitialWindDir = static_cast<uint16_t>(params.m_windAngle.y));
            uint16_t nShortAngle = static_cast<uint16_t>(static_cast<float>(pWind->m_EnvWindShared.m_iInitialWindDir) * (65536.0f / 360.0f));
            pWind->m_EnvWindShared.m_iInitialWindDir = static_cast<uint16_t>(static_cast<float>(nShortAngle) * (360.0f / 65536.0f));
        }
    }
}
