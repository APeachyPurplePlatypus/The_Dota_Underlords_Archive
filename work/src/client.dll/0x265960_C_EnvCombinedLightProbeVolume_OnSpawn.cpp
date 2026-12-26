// src: RTTI (.?AVC_EnvCombinedLightProbeVolume@@ in client.dll:0x265960);
//      schema (work/schemas/client.dll.json C_EnvCombinedLightProbeVolume, sizeof 0x1600)
// Reconstructed C_EnvCombinedLightProbeVolume::OnSpawn (client.dll:0x265960, 124 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/base_light_probe_volume.h"
#include "../../include/source2/itoolobject.h"

extern void EntityInstance_Spawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540

class CBaseCubemap_Layout : public IToolObject {
public:
    uint8_t m_OpaqueHead[0x08];        // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque CBaseCubemap prefix before m_hTexture (+0x10)
    void* m_hTexture;                  // +0x10
    bool m_bCustomTexture;             // +0x18
    uint8_t m_OpaqueGap19[0x07];       // +0x19..+0x20 // RULE-EXCEPTION: filler-member, opaque alignment gap before m_vBoxMins (+0x20)
    Vector m_vBoxMins;                 // +0x20
    Vector m_vBoxMaxs;                 // +0x2c
    uint64_t m_LightGroups;            // +0x38
    bool m_bMoveable;                  // +0x40
    int32_t m_nHandshake;              // +0x44
    int32_t m_nEnvCubeMapArrayIndex;   // +0x48
    int32_t m_nIndoorOutdoorLevel;     // +0x4c
    int32_t m_nBlurPassCount;          // +0x50
    uint8_t m_OpaqueGap54[0x04];       // +0x54..+0x58 // RULE-EXCEPTION: filler-member, opaque alignment gap before m_bStartDisabled (+0x58)
    bool m_bStartDisabled;             // +0x58
    int32_t m_nMode;                   // +0x5c
    uint8_t m_OpaqueMid[0x6c];         // +0x60..+0xcc // RULE-EXCEPTION: filler-member, opaque CBaseCubemap state before m_vecColor (+0xcc)
    Vector m_vecColor;                 // +0xcc
    uint64_t m_CubemapResource;        // +0xd8
};

class C_EnvCombinedLightProbeVolume : public C_BaseEntity, public CBaseCubemap_Layout, public CBaseLightProbeVolume {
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
    void* m_pSceneCubemapObj;                            // +0x15e8
    void* m_pSceneLightProbeObj;                         // +0x15f0
    bool m_bDirty;                                       // +0x15f8
    bool m_bEnabled;                                     // +0x15f9
    uint8_t m_nTailAlign[6];                             // +0x15fa..+0x1600

    void SetColor(Color val) {
        if (*reinterpret_cast<const int32_t*>(&m_Color) != *reinterpret_cast<const int32_t*>(&val)) {
            m_Color = val;
        }
    }
    void OnSpawn(CEntityKeyValues* pKV);
};
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_Color) == 0x1578, "m_Color offset");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_flBrightness) == 0x157c, "m_flBrightness offset");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_bStartDisabled) == 0x15e0, "m_bStartDisabled offset");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_bEnabled) == 0x15f9, "m_bEnabled offset");
static_assert(sizeof(C_EnvCombinedLightProbeVolume) == 0x1600, "C_EnvCombinedLightProbeVolume size");

void C_EnvCombinedLightProbeVolume::OnSpawn(CEntityKeyValues* pKV) {
    EntityInstance_Spawn(this, pKV);
    Spawn(pKV);
    bool bEnabled = !m_bStartDisabled;
    if (m_bEnabled != bEnabled) {
        m_bEnabled = bEnabled;
    }
    SetColor(Color(255, 255, 255, 255));
    if (m_flBrightness != 1.0f) {
        m_flBrightness = 1.0f;
    }
}
