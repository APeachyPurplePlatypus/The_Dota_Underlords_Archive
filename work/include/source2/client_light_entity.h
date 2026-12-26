#pragma once
// src: RTTI .?AVC_LightEntity@@ and .?AVCLightComponent@@; schema C_LightEntity (client.dll.json: base C_BaseModelEntity 0x6e8)
//      and CLightComponent (sizeof 0x190, 60 fields); str "SetLightEnabled", "SetLightColor", "SetLightBrightness",
//      "SetAppearance", "SetCustomAppearance" (input table of the entity class getter client.dll:0x28eb80). Server twin of the
//      entity: server_light_entity.h. The component was moved here from src/client.dll/0x252ff0_CEntityComponentHelperT.cpp.
#include "client_networkvar.h"
#include "tier1/utlsignalslot.h"
#include "tier1/utlstring.h"
#include "variant.h"

const fieldtype_t FIELD_COLOR32 = static_cast<fieldtype_t>(9); // src: public Source SDK datamap.h

// src: public Source SDK color.h (whole-value compare)
inline bool operator!=(const Color& lhs, const Color& rhs) {
    return *reinterpret_cast<const int32_t*>(&lhs) != *reinterpret_cast<const int32_t*>(&rhs);
}

struct SceneLightDesc_t;

// Schema: work/schemas/client.dll.json CLightComponent (sizeof 0x190 = 400 B, 60 fields)
// src: RTTI has two bases, CEntityComponent at 0 and CUtlSlot at +0x08.
class CLightComponent : public CEntityComponent, public CUtlSlot {
public:
    CLightComponent(); // src: client.dll:0x24f4b0
    ~CLightComponent(); // destroys the scene light; expanded in client.dll:0x252ff0's DestroyComponent

    static datamap_t m_DataMap;

    // Change callbacks; the names are the strings registered with them. guess: parameter names
    void LightRangeChanged(C_BaseEntity* pEntity, const float* pNewValue); // src: client.dll:0x250ed0 (registered at 0x313356)
    void LightRenderingChanged();                                          // src: client.dll:0x250eb0 (0x313390)
    void LightShapeChanged();                                              // src: client.dll:0x250f00 (0x3133c6)
    void MixedShadowsChanged();                                            // src: client.dll:0x250f20 (0x313408)
    void PopulateLightDesc(SceneLightDesc_t* pDesc, const void* pNodeToWorld); // src: client.dll:0x24f750; guess: name

    void* m_pOwnerEntity;                  // +0x0040
    CNetworkVarChainer __m_pChainEntity;   // +0x0048..+0x0060
    class CSceneObject* m_pSceneLight;     // +0x0060 (inside schema __m_pChainEntity span 45 B)
    void* m_hRenderCallback;               // +0x0068 guess: name; the light's callback in its entity's render component (client.dll:0x28de50)
    uint8_t m_nUnreferenced70[4];          // +0x0070..+0x0074 use not known
    bool m_bShapeChanged;                  // +0x0074 guess: name; set by the range and shape callbacks (client.dll:0x250eea, 0x250f04)
    CNetworkVarBase<Color> m_Color;         // +0x0075 (not aligned; schema offset 117)
    CNetworkVarBase<float> m_flBrightness;  // +0x007c
    float m_flBrightnessMult;              // +0x0080
    float m_flRange;                       // +0x0084
    float m_flFalloff;                     // +0x0088
    float m_flAttenuation0;                // +0x008c
    float m_flAttenuation1;                // +0x0090
    float m_flAttenuation2;                // +0x0094
    float m_flTheta;                       // +0x0098
    float m_flPhi;                         // +0x009c
    uint32_t m_lightCookie;                // +0x00a0
    int32_t m_nCascades;                   // +0x00a4
    int32_t m_nCastShadows;                // +0x00a8
    int32_t m_nShadowWidth;                // +0x00ac
    int32_t m_nShadowHeight;               // +0x00b0
    uint32_t m_bRenderDiffuse;             // +0x00b4
    int32_t m_nRenderSpecular;             // +0x00b8
    uint32_t m_bRenderTransmissive;        // +0x00bc
    float m_flOrthoLightWidth;             // +0x00c0
    float m_flOrthoLightHeight;            // +0x00c4
    CNetworkVarBase<int32_t> m_nStyle;      // +0x00c8
    CNetworkVarBase<CUtlString> m_Pattern;  // +0x00d0
    float m_flShadowCascadeDistance0;      // +0x00d8
    float m_flShadowCascadeDistance1;      // +0x00dc
    float m_flShadowCascadeDistance2;      // +0x00e0
    float m_flShadowCascadeDistance3;      // +0x00e4
    int32_t m_nShadowCascadeResolution0;   // +0x00e8
    int32_t m_nShadowCascadeResolution1;   // +0x00ec
    int32_t m_nShadowCascadeResolution2;   // +0x00f0
    int32_t m_nShadowCascadeResolution3;   // +0x00f4
    int32_t m_nBakeLightIndex;             // +0x00f8
    float m_flBakeLightIndexScale;         // +0x00fc
    bool m_bUsesIndexedBakedLighting;      // +0x0100
    uint8_t m_bRenderToCubemaps[3];        // +0x0101
    int32_t m_nPriority;                   // +0x0104
    uint64_t m_LightGroups;                // +0x0108
    int32_t m_nDirectLight;                // +0x0110
    int32_t m_nIndirectLight;              // +0x0114
    float m_flFadeMinDist;                 // +0x0118
    float m_flFadeMaxDist;                 // +0x011c
    float m_flShadowFadeMinDist;           // +0x0120
    float m_flShadowFadeMaxDist;           // +0x0124
    CNetworkVarBase<bool> m_bEnabled;       // +0x0128
    uint8_t m_bFlicker[3];                 // +0x0129
    uint8_t m_vPrecomputedBoundsMins[12];  // +0x012c
    uint8_t m_vPrecomputedBoundsMaxs[12];  // +0x0138
    float m_flPrecomputedMaxRange;         // +0x0144
    uint8_t m_vPrecomputePosition[12];     // +0x0148
    uint8_t m_vPrecomputeDirection[12];    // +0x0154
    uint8_t m_vPrecomputeUp[12];           // +0x0160
    int32_t m_nFogLightingMode;            // +0x016c
    float m_flFogContributionStength;      // +0x0170
    float m_flNearClipPlane;               // +0x0174
    uint32_t m_SkyColor;                   // +0x0178
    float m_flSkyIntensity;                // +0x017c
    bool m_bLowerHemisphereIsBlack;        // +0x0180
    uint8_t m_SkyAmbientBounce[4];         // +0x0181
    uint8_t m_bMixedShadows[3];            // +0x0185
    CNetworkVarBase<float> m_flLightStyleStartTime; // +0x0188
    float m_flMixedShadowsChangeTime;      // +0x018c guess: name; -FLT_MAX in the constructor (client.dll:0x24f715), not in the schema
};
static_assert(offsetof(CLightComponent, m_pSceneLight) == 0x60, "CLightComponent::m_pSceneLight offset");
static_assert(offsetof(CLightComponent, m_Pattern) == 0xd0, "CLightComponent::m_Pattern offset");
static_assert(offsetof(CLightComponent, m_flMixedShadowsChangeTime) == 0x18c, "CLightComponent::m_flMixedShadowsChangeTime offset");
static_assert(sizeof(CLightComponent) == 0x190, "CLightComponent size");

// The record an input adapter builds on its stack for a handler that takes one argument (server.dll:0x3c67a0): the value is
// passed by pointer, unlike inputdata_t of the class data descriptions. guess: name of the type; members from the adapter.
struct EntInputRecord_t {
    CEntityInstance* m_pActivator; // +0x00
    CEntityInstance* m_pCaller;    // +0x08
    void* m_pContext;              // +0x10
    const CVariant* m_pValue;      // +0x18
    int32_t m_nOutputID;           // +0x20
};
static_assert(sizeof(EntInputRecord_t) == 0x28, "EntInputRecord_t size");

class C_LightEntity : public C_BaseModelEntity {
public:
    // Input handlers bound in client.dll:0x28eb80. guess: method names (Input + input table name).
    void InputSetLightEnabled(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);
    void InputSetLightColor(EntInputRecord_t& input);
    void InputSetLightBrightness(EntInputRecord_t& input);
    void InputSetAppearance(EntInputRecord_t& input);
    void InputSetCustomAppearance(EntInputRecord_t& input);

    // src: client.dll:0x28dc10, slot 7; name as for CInfoParticleTarget (0x28b930), the class before it calls the entity instance's 0xa69540
    void OnPreSpawn(CEntityKeyValues* pKV);
    void UpdateOnRemove() override; // client.dll:0x28de50 (shared by every light class)
    void ComputeWorldSpaceSurroundingBox(Vector* pWorldMins, Vector* pWorldMaxs) override; // slot 60, client.dll:0x28e130

    CLightComponent* m_CLightComponent; // +0x6e8
};
static_assert(offsetof(C_LightEntity, m_CLightComponent) == 0x6e8, "C_LightEntity::m_CLightComponent");
