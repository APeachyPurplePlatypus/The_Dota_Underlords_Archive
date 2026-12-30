#pragma once
// src: RTTI .?AVC_GlobalLight@@ (client.dll), schema CGlobalLightBase (0x558 bytes in the data description, client.dll:0x5cae40)
//      and C_GlobalLight; the light keeps the settings in a base class behind the entity.
#include "client_entities.h"
#include "entity_handle_parts.h"
#include "itoolobject.h"
#include "tier1/utldict.h"

extern QAngle vec3_angle; // src: client.dll:0x111d0c0
void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: client.dll:0xad5b70
bool EntityKeyValueToVector(const CEntityKeyValues::KeyValueInfo_t* value, Vector* result); // src: guess - client.dll:0x2802f0, "%g %g %g"

class CGlobalLightBase : public IToolObject {
public:
    void InitFromKeyValues(CEntityKeyValues* pKeyValues); // client.dll:0x5d1f40; guess: name

    uint8_t m_Opaque08[8]; // +0x008 // RULE-EXCEPTION: filler-member, no schema fields until m_bSpotLight
    bool m_bSpotLight;
    Vector m_SpotLightOrigin;
    QAngle m_SpotLightAngles;
    Vector m_ShadowDirection;
    Vector m_AmbientDirection;
    Vector m_SpecularDirection;
    Vector m_InspectorSpecularDirection;
    float m_flSpecularPower;
    float m_flSpecularIndependence;
    Color m_SpecularColor;
    bool m_bStartDisabled;
    bool m_bEnabled;
    Color m_LightColor;
    Color m_HeroLightColor;
    Color m_AOGradientBottomColor;
    bool m_bEnableRainFx;
    Color m_AmbientColor1;
    Color m_AmbientColor2;
    Color m_AmbientColor3;
    float m_flSunDistance;
    float m_flFOV;
    float m_flNearZ;
    float m_flFarZ;
    bool m_bEnableShadows;
    bool m_bOldEnableShadows;
    bool m_bBackgroundClearNotRequired;
    float m_flCloudScale;
    float m_flCloud1Speed;
    float m_flCloud1Direction;
    float m_flCloud2Speed;
    float m_flCloud2Direction;
    uint8_t m_Opaqueac[0x50]; // +0x0ac // RULE-EXCEPTION: filler-member, remaining schema settings before frustum corners
    Vector m_WorldPoints[8];      // +0x0fc
    uint8_t m_Opaque15c[4];       // +0x15c // RULE-EXCEPTION: filler-member, no evidence yet
    Vector m_vecLastPosition;     // +0x160 guess: name; far outside the world at the start
    uint8_t m_Opaque16c[0x80];    // +0x16c // RULE-EXCEPTION: filler-member, no evidence yet
    float m_flUnk1ec;             // +0x1ec starts at 1
    uint8_t m_Opaque1f0[0x10];    // +0x1f0 // RULE-EXCEPTION: filler-member, no evidence yet
    int32_t m_nUnk200;            // +0x200
    uint8_t m_Opaque204;          // +0x204 // RULE-EXCEPTION: filler-member, no evidence yet
    bool m_bUnk205;               // +0x205
    uint8_t m_Opaque206[0x0a];    // +0x206 // RULE-EXCEPTION: filler-member, no evidence yet
    float m_flUnk210;             // +0x210 starts at 8
    float m_flUnk214;             // +0x214 starts at 0.005
    uint8_t m_Opaque218[0x0c];    // +0x218 // RULE-EXCEPTION: filler-member, no evidence yet
    int32_t m_nUnk224;            // +0x224 starts at 1
    uint8_t m_Opaque228[0x0c];    // +0x228 // RULE-EXCEPTION: filler-member, no evidence yet
    bool m_bUnk234;               // +0x234 starts true
    void* m_pUnk238;              // +0x238
    void* m_pUnk240;              // +0x240
    uint8_t m_Opaque248[0x168];   // +0x248 // RULE-EXCEPTION: filler-member, no evidence yet
    CUtlString m_strSkyboxName;   // +0x3b0 guess: name, after the warning of C_GlobalLight::Spawn
    int32_t m_nSkyboxSlot;        // +0x3b8 guess: name; 0 is the main world
    float m_flUnk3bc[4];          // +0x3bc
    uint8_t m_Opaque3cc[0x12c];   // +0x3cc // RULE-EXCEPTION: filler-member, schema members that the functions here do not read
    CEntityHandle m_hEnvWind;     // +0x4f8
    CEntityHandle m_hEnvSky;      // +0x4fc
    uint8_t m_Opaque500[0x58];    // +0x500 // RULE-EXCEPTION: filler-member, the rest of the schema class
};
static_assert(offsetof(CGlobalLightBase, m_SpotLightOrigin) == 0x14, "m_SpotLightOrigin");
static_assert(offsetof(CGlobalLightBase, m_ShadowDirection) == 0x2c, "m_ShadowDirection");
static_assert(offsetof(CGlobalLightBase, m_AmbientColor3) == 0x7f, "m_AmbientColor3");
static_assert(offsetof(CGlobalLightBase, m_flCloud2Direction) == 0xa8, "m_flCloud2Direction");
static_assert(offsetof(CGlobalLightBase, m_WorldPoints) == 0xfc, "m_WorldPoints");
static_assert(offsetof(CGlobalLightBase, m_vecLastPosition) == 0x160, "m_vecLastPosition");
static_assert(offsetof(CGlobalLightBase, m_nUnk224) == 0x224, "m_nUnk224");
static_assert(offsetof(CGlobalLightBase, m_strSkyboxName) == 0x3b0, "m_strSkyboxName");
static_assert(offsetof(CGlobalLightBase, m_hEnvWind) == 0x4f8, "m_hEnvWind");
static_assert(sizeof(CGlobalLightBase) == 0x558, "CGlobalLightBase size");

class C_GlobalLight : public C_BaseEntity, public CGlobalLightBase {
public:
    void SpawnFromKeyValues(CEntityKeyValues* pKeyValues) override; // slot 7, client.dll:0x5cb5c0
    void UpdateOnRemove() override;                                 // slot 10, client.dll:0x5cb1c0
    void ClientThink();                                             // client.dll:0x65b3c7 as a callback; guess: name
    void InitRainFx(CEntityKeyValues* pKeyValues);                  // client.dll:0x5cba40; guess: name

    int32_t m_WindClothForceHandle; // +0xa30
    uint8_t m_Opaquea34[0x1c];      // +0xa34 // RULE-EXCEPTION: filler-member, a vector at +0xa38
    CUtlString m_strName;           // +0xa50 guess: name; the key of the light in its dictionary
};
static_assert(offsetof(C_GlobalLight, m_strName) == 0xa50, "m_strName");
