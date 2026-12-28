#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvCombinedLightProbeVolume 0x1600 [18 fields],
//      C_EnvCubemap 0x618 [15 fields]);
//      RTTI (.?AVC_EnvCombinedLightProbeVolume@@, .?AVC_EnvCubemap@@,
//      .?AVCBaseCubemap@@, .?AVCBaseLightProbeVolume@@, .?AVIToolObject@@ in client.dll)
// Canonical Source 2 C_EnvCombinedLightProbeVolume & C_EnvCubemap header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "base_light_probe_volume.h"
#include "itoolobject.h"
#include "interfaces/iscenesystem.h"

// IToolObject (11 slots, destructor in slot 3): itoolobject.h

struct CCubemapSceneResource {
    int32_t m_nCubemapIndex;           // +0x00 (+0xd8 inside CBaseCubemap, +0x5b0 inside C_EnvCubemap)
    uint32_t m_nTailAlign;             // +0x04

    void DestroyResources();           // src: client.dll:0x268410
};
static_assert(sizeof(CCubemapSceneResource) == 0x08, "CCubemapSceneResource size");

class CBaseCubemap : public IToolObject {
public:
    uint8_t m_OpaqueHead[0x08];        // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque CBaseCubemap prefix before m_hTexture (+0x10)
    void* m_hTexture;                  // +0x10 (+0x4e8)
    bool m_bCustomTexture;             // +0x18 (+0x4f0)
    float m_flInfluenceRadius;         // +0x1c (+0x4f4) guess: name (C_EnvCubemap::m_flInfluenceRadius); the range of the light, client.dll:0x2699a7
    Vector m_vBoxMins;                 // +0x20 (+0x4f8)
    Vector m_vBoxMaxs;                 // +0x2c (+0x504)
    uint64_t m_LightGroups;            // +0x38 (+0x510)
    bool m_bMoveable;                  // +0x40 (+0x518)
    int32_t m_nHandshake;              // +0x44 (+0x51c)
    int32_t m_nEnvCubeMapArrayIndex;   // +0x48 (+0x520)
    int32_t m_nIndoorOutdoorLevel;     // +0x4c (+0x524)
    int32_t m_nBlurPassCount;          // +0x50 (+0x528)
    uint8_t m_OpaqueGap54[0x04];       // +0x54..+0x58 // RULE-EXCEPTION: filler-member, opaque alignment gap before m_bStartDisabled (+0x58)
    bool m_bStartDisabled;             // +0x58 (+0x530)
    int32_t m_nMode;                   // +0x5c (+0x534)
    uint8_t m_OpaqueMid[0x6c];         // +0x60..+0xcc // RULE-EXCEPTION: filler-member, opaque CBaseCubemap state before m_vecColor (+0xcc)
    Vector m_vecColor;                 // +0xcc (+0x5a4)
    CCubemapSceneResource m_CubemapResource; // +0xd8 (+0x5b0)

    void RefreshTextureResources(); // src: guess - client.dll:0x269680 rebuilds texture data and updates the scene resource
    void* CreateCubemapInternal(void* pWorld); // src: client.dll:0x269880
    void UpdateCubemapObject(void* pObj, const matrix3x4_t& transform, bool bEnabled); // src: client.dll:0x269aa0
    void* CreateCubemapSceneObject(const matrix3x4_t& transform, void* pWorld);
};
static_assert(offsetof(CBaseCubemap, m_bStartDisabled) == 0x58, "CBaseCubemap::m_bStartDisabled");
static_assert(offsetof(CBaseCubemap, m_CubemapResource) == 0xd8, "CBaseCubemap::m_CubemapResource");
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap size");

// src: schema (work/schemas/client.dll.json C_EnvCombinedLightProbeVolume, sizeof 0x1600, 18 fields)
//      RTTI MI: C_BaseEntity (+0x0), CBaseCubemap (+0x4d8), CBaseLightProbeVolume (+0x5b8)
class C_EnvCombinedLightProbeVolume : public C_BaseEntity, public CBaseCubemap, public CBaseLightProbeVolume {
public:
    Color m_Color;                                       // +0x1578
    float m_flBrightness;                                // +0x157c
    void* m_hCubemapTexture;                             // +0x1580
    bool m_bCustomCubemapTexture;                        // +0x1588
    void* m_hLightProbeTexture;                          // +0x1590
    void* m_hLightProbeDirectLightIndicesTexture;        // +0x1598
    void* m_hLightProbeDirectLightScalarsTexture;        // +0x15a0
    Vector m_vBoxMins;                                   // +0x15a8
    Vector m_vBoxMaxs;                                   // +0x15b4
    uint64_t m_LightGroups;                              // +0x15c0
    bool m_bMoveable;                                    // +0x15c8
    int32_t m_nHandshake;                                // +0x15cc
    int32_t m_nEnvCubeMapArrayIndex;                     // +0x15d0
    int32_t m_nIndoorOutdoorLevel;                       // +0x15d4
    int32_t m_nHmdBrightnessLevel;                       // +0x15d8
    int32_t m_nGgxCubemapBlurAccumulationPassCount;      // +0x15dc
    bool m_bStartDisabled;                               // +0x15e0
    CSceneObject* m_pSceneCubemapObj;                      // +0x15e8 (schema m_bStartDisabled span +0x15e0..+0x15f9)
    CSceneObject* m_pSceneLightProbeObj;                 // +0x15f0
    bool m_bDirty;                                       // +0x15f8
    bool m_bEnabled;                                     // +0x15f9
    uint8_t m_nTailAlign[6];                             // +0x15fa..+0x1600

    void BaseLightProbeUpdateOnRemove();            // src: client.dll:0x7c56c0
    bool v116(int slot) override;                   // src: slot 116, client.dll:0x266020
};
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_Color) == 0x1578, "m_Color offset");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_pSceneCubemapObj) == 0x15e8, "m_pSceneCubemapObj offset");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_bEnabled) == 0x15f9, "m_bEnabled offset");
static_assert(sizeof(C_EnvCombinedLightProbeVolume) == 0x1600, "C_EnvCombinedLightProbeVolume size");

// src: schema (work/schemas/client.dll.json C_EnvCubemap, sizeof 0x618, 15 fields)
//      RTTI MI: C_BaseEntity (+0x0), CBaseCubemap (+0x4d8)
class C_EnvCubemap : public C_BaseEntity, public CBaseCubemap {
public:
    void* m_hCubemapTexture;                        // +0x05b8
    bool m_bCustomCubemapTexture;                   // +0x05c0
    float m_flInfluenceRadius;                      // +0x05c4
    Vector m_vBoxProjectMins;                       // +0x05c8
    Vector m_vBoxProjectMaxs;                       // +0x05d4
    uint64_t m_LightGroups;                         // +0x05e0
    bool m_bMoveable;                               // +0x05e8
    int32_t m_nHandshake;                           // +0x05ec
    int32_t m_nEnvCubeMapArrayIndex;                // +0x05f0
    int32_t m_nIndoorOutdoorLevel;                  // +0x05f4
    int32_t m_nGgxCubemapBlurAccumulationPassCount; // +0x05f8
    float m_flEdgeFadeDist;                         // +0x05fc
    bool m_bStartDisabled;                          // +0x0600
    bool m_bDefaultEnvMap;                          // +0x0601
    CSceneObject* m_pSceneCubemapObj;                 // +0x0608
    bool m_bEnabled;                                // +0x0610
    uint8_t m_nCubemapTailAlign[7];                 // +0x0611..+0x0618

    void BaseEntityPreSpawn(CEntityKeyValues* pKV); // src: client.dll:0xa69540
    void BaseCubemapUpdateOnRemove();               // src: client.dll:0x7c56c0
    void OnCubemapSpawn(CEntityKeyValues* pKV);
    void UpdateOnRemove();
    bool v116(int slot) override;                   // src: slot 116, client.dll:0x26b680
};
static_assert(offsetof(C_EnvCubemap, m_hCubemapTexture) == 0x05b8, "C_EnvCubemap::m_hCubemapTexture offset");
static_assert(offsetof(C_EnvCubemap, m_bStartDisabled) == 0x0600, "C_EnvCubemap::m_bStartDisabled offset");
static_assert(offsetof(C_EnvCubemap, m_pSceneCubemapObj) == 0x0608, "C_EnvCubemap::m_pSceneCubemapObj offset");
static_assert(offsetof(C_EnvCubemap, m_bEnabled) == 0x0610, "C_EnvCubemap::m_bEnabled offset");
static_assert(sizeof(C_EnvCubemap) == 0x618, "C_EnvCubemap size");
