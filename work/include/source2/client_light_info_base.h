#pragma once
// src: RTTI .?AVCLightInfoBase@@ : IToolObject (vtable client.dll:0xecd760, 12 slots: slot 3 the destructor, slot 4
//      the key-value reader 0x982d20, slot 11 the schema binding getter 0x9824d0); schema CLightInfoBase in
//      work/schemas/client.dll.json (sizeof 0x3f8, 107 fields; client only).
// The lighting description of a map (day / night pairs: most settings are arrays of two). Constructor client.dll:0x982720
// (one argument, defaulted: the schema class ops pass null; it is stored at +0x08), copy assignment 0x990d70 and the
// virtual destructor 0x9829d0 are out of line.
// Array element types and counts are the ones the class registers in op 0 of its schema class ops (client.dll:0x990450:
// FindType_FixedArray(element, 2, size, alignment) for 38 fields); the other member types are the schema's type ids.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector / QAngle come from client_entities.h
#endif
#include "mathlib_types.h"   // Vector2D
#include "tier1/kv3.h"       // Vector4D
#include "tier1/utlstring.h" // CUtlString
#include "itoolobject.h"
#include "resource_strong_handle.h"

class CSchemaClassBinding;
class ISchemaSystemTypeScope;

class CLightInfoBase : public IToolObject {
public:
    CLightInfoBase(C_BaseEntity* pOuter = nullptr);                    // src: client.dll:0x982720. guess: parameter type
    CLightInfoBase& operator=(const CLightInfoBase& src);              // src: client.dll:0x990d70
    ~CLightInfoBase() override;                                        // src: client.dll:0x9829d0 (slot 3)
    void ReadKeyValues(const CEntityKeyValues* pKeyValues) override;   // src: client.dll:0x982d20 (slot 4)
    void ReadKeyValues(const CEntityKeyValues* pKeyValues, bool bSpawning); // src: client.dll:0x982d30 (slot 4 passes false); guess: parameter name
    virtual CSchemaClassBinding* Schema_DynamicBinding();              // slot 11 (+0x58): client.dll:0x9824d0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into op 0 of the class ops

    C_BaseEntity* m_pOuter; // +0x0008 guess: name and pointee (the constructor argument; not a schema field)
    Vector2D m_origin2D;                                           // +0x0010
    Color m_Color[2];                                              // +0x0018
    float m_LightScale[2];                                         // +0x0020
    Color m_HeroColor[2];                                          // +0x0028
    float m_HeroLightScale[2];                                     // +0x0030
    Color m_AOGradientBottomColor[2];                              // +0x0038
    bool m_bEnableRainFx;                                          // +0x0040
    float m_flRainInnerRadius;                                     // +0x0044
    float m_flRainOuterRadius;                                     // +0x0048
    float m_flRainInnerAmount;                                     // +0x004c
    Color m_AmbientColor[2];                                       // +0x0050
    float m_AmbientScale[2];                                       // +0x0058
    Color m_ShadowColor[2];                                        // +0x0060
    Color m_ShadowSecondaryColor[2];                               // +0x0068
    float m_ShadowScale[2];                                        // +0x0070
    float m_ShadowGroundScale[2];                                  // +0x0078
    Color m_SpecularColor[2];                                      // +0x0080
    float m_flSpecularPower[2];                                    // +0x0088
    float m_flSpecularIndependence[2];                             // +0x0090
    Vector m_SpecularDirection[2];                                 // +0x0098
    Vector m_InspectorSpecularDirection[2];                        // +0x00b0
    Vector m_LightDirection[2];                                    // +0x00c8
    Vector m_AmbientDirection[2];                                  // +0x00e0
    Color m_FogColor[2];                                           // +0x00f8
    float m_FogStart[2];                                           // +0x0100
    float m_FogEnd[2];                                             // +0x0108
    float m_HeightFogValue[2];                                     // +0x0110
    Color m_HeightFogColor[2];                                     // +0x0118
    float m_FoWDarkness[2];                                        // +0x0120
    float m_FoWColorR[2];                                          // +0x0128
    float m_FoWColorG[2];                                          // +0x0130
    float m_FoWColorB[2];                                          // +0x0138
    Color m_InspectorViewFogColor[2];                              // +0x0140
    QAngle m_windAngle;                                            // +0x0148
    float m_flWindAmount[2];                                       // +0x0154
    float m_flMinWind;                                             // +0x015c
    float m_flMaxWind;                                             // +0x0160
    float m_flMinGust;                                             // +0x0164
    float m_flMaxGust;                                             // +0x0168
    float m_flMinGustDelay;                                        // +0x016c
    float m_flMaxGustDelay;                                        // +0x0170
    float m_flGustDuration;                                        // +0x0174
    float m_flGustDirChange;                                       // +0x0178
    QAngle m_skyboxAngle[2];                                       // +0x017c
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hSkyboxMaterial[2]; // +0x0198
    Color m_vSkyboxTintColor[2];                                   // +0x01a8
    uint8_t m_nSkyboxFogType;                                      // +0x01b0
    float m_flSkyboxAngularFogMaxEnd;                              // +0x01b4
    float m_flSkyboxAngularFogMaxStart;                            // +0x01b8
    float m_flSkyboxAngularFogMinStart;                            // +0x01bc
    float m_flSkyboxAngularFogMinEnd;                              // +0x01c0
    Vector4D m_vAngularParams;                                     // +0x01c4
    Color m_vHeightFogColor[2];                                    // +0x01d4
    float m_flFogMaxZ;                                             // +0x01dc
    float m_flFogDensity[2];                                       // +0x01e0
    float m_flFogFalloff;                                          // +0x01e8
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hFogTexture0; // +0x01f0 guess: resource type (schema type id 0x21, shared by every texture handle of the class)
    float m_flFogLayer0Rotation;                                   // +0x01f8
    float m_flFogLayer0Scale;                                      // +0x01fc
    float m_flFoglayer0ScrollU[2];                                 // +0x0200
    float m_flFoglayer0ScrollV[2];                                 // +0x0208
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hFogTexture1; // +0x0210 guess: resource type (schema type id 0x21, shared by every texture handle of the class)
    float m_flFogLayer1Rotation;                                   // +0x0218
    float m_flFogLayer1Scale;                                      // +0x021c
    float m_flFoglayer1ScrollU[2];                                 // +0x0220
    float m_flFoglayer1ScrollV[2];                                 // +0x0228
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hFogTextureOpacity; // +0x0230 guess: resource type (schema type id 0x21, shared by every texture handle of the class)
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hWaterFlowMapTexture; // +0x0238 guess: resource type (schema type id 0x21, shared by every texture handle of the class)
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hFogFlowMapTexture; // +0x0240 guess: resource type (schema type id 0x21, shared by every texture handle of the class)
    float m_flFogExclusionInnerRadius;                             // +0x0248
    float m_flFogExclusionHeightBias;                              // +0x024c
    int32_t m_nHeightFogType;                                      // +0x0250 guess: name. Not a schema field; read from the map key "height_fog_type" (key hash 0x876e2b8c, client.dll:0x988029)
    float m_flCausticSpeedScale;                                   // +0x0254
    float m_flCausticAmplitudeScale;                               // +0x0258
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hColorWarp;   // +0x0260 guess: resource type (schema type id 0x21, shared by every texture handle of the class)
    float m_flColorWarpBlendToFull;                                // +0x0268
    float m_fInnerRadius;                                          // +0x026c
    float m_fOuterRadius;                                          // +0x0270
    float m_flLightning_specular_pow_scale_min;                    // +0x0274
    float m_flLightning_specular_pow_scale_max;                    // +0x0278
    Color m_lightningColor;                                        // +0x027c
    float m_flLightningIntensityMin;                               // +0x0280
    float m_flLightningIntensityMax;                               // +0x0284
    float m_flLightningElevation;                                  // +0x0288
    float m_flLightningSpecularIntensity;                          // +0x028c
    float m_flFarZOverride;                                        // +0x0290
    float m_flAmbientShadowAmount;                                 // +0x0294
    int32_t m_nWeatherType;                                        // +0x0298
    int32_t m_nSkyboxSlot;                                         // +0x029c guess: name; 0 the world, 1..4 a 3d skybox (client.dll:0x9890a4; str "Too many 3d skyboxes! Cannot find a slot for skybox %s!\n")
    CUtlString m_WeatherEffect;                                    // +0x02a0
    float m_flLightning_period_min;                                // +0x02a8
    float m_flLightning_period_max;                                // +0x02ac
    float m_flLightning_duration_min;                              // +0x02b0
    float m_flLightning_duration_max;                              // +0x02b4
    float m_flLightning_fluctuation_min;                           // +0x02b8
    float m_flLightning_fluctuation_max;                           // +0x02bc
    char m_pszLightningSound[260];                                 // +0x02c0
    float m_flNextLightningStartTime;                              // +0x03c4
    float m_flNextLightningEndTime;                                // +0x03c8
    float m_flLightningFluctuationTimeStart;                       // +0x03cc
    float m_flLightningFluctuationTimeEnd;                         // +0x03d0
    float m_flLightningNumFluctuations;                            // +0x03d4
    float m_flNextLightningSoundTime;                              // +0x03d8
    bool m_bPlayLightingSound;                                     // +0x03dc
    float m_flLightningEventMagnitude;                             // +0x03e0
    float m_flLightningScale;                                      // +0x03e4
    float m_flLightningFluctuation;                                // +0x03e8
    float m_flLightningAngle;                                      // +0x03ec
    float m_flLightningEventPercentage;                            // +0x03f0
};
static_assert(offsetof(CLightInfoBase, m_origin2D) == 0x10, "CLightInfoBase::m_origin2D offset");
static_assert(offsetof(CLightInfoBase, m_hSkyboxMaterial) == 0x198, "CLightInfoBase::m_hSkyboxMaterial offset");
static_assert(offsetof(CLightInfoBase, m_flCausticSpeedScale) == 0x254, "CLightInfoBase::m_flCausticSpeedScale offset");
static_assert(offsetof(CLightInfoBase, m_pszLightningSound) == 0x2c0, "CLightInfoBase::m_pszLightningSound offset");
static_assert(offsetof(CLightInfoBase, m_flLightningEventPercentage) == 0x3f0, "CLightInfoBase::m_flLightningEventPercentage offset");
static_assert(sizeof(CLightInfoBase) == 0x3f8, "CLightInfoBase size");
