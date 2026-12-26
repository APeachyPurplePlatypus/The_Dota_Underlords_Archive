#pragma once
// src: RTTI (.?AVC_EnvLightProbeVolume@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EnvLightProbeVolume, sizeof 5368, 12 fields)
// Canonical Source 2 C_EnvLightProbeVolume header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "base_light_probe_volume.h"
#include "interfaces/iscenesystem.h"

extern void LightProbe_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540

class C_EnvLightProbeVolume : public C_BaseEntity, public CBaseLightProbeVolume {
public:
    uint64_t m_hLightProbeTexture;                   // +0x1498 (5272)
    uint64_t m_hLightProbeDirectLightIndicesTexture; // +0x14a0 (5280)
    uint64_t m_hLightProbeDirectLightScalarsTexture; // +0x14a8 (5288)
    Vector m_vBoxMins;                               // +0x14b0 (5296)
    Vector m_vBoxMaxs;                               // +0x14bc (5308)
    uint64_t m_LightGroups;                          // +0x14c8 (5320)
    bool m_bMoveable;                                // +0x14d0 (5328)
    uint8_t m_nAlign14D1[3];                         // +0x14d1..+0x14d4
    int32_t m_nHandshake;                            // +0x14d4 (5332)
    int32_t m_nIndoorOutdoorLevel;                   // +0x14d8 (5336)
    int32_t m_nHmdBrightnessLevel;                   // +0x14dc (5340)
    bool m_bStartDisabled;                           // +0x14e0 (5344)
    uint8_t m_nAlign14E1[7];                         // +0x14e1..+0x14e8
    CSceneObject* m_pSceneLightProbeObject;          // +0x14e8
    bool m_bDirty;                                   // +0x14f0
    bool m_bEnabled;                                 // +0x14f1 (5361)
    uint8_t m_nAlign14F2[6];                         // +0x14f2..+0x14f8

    void OnSpawn(CEntityKeyValues* pKV); // src: client.dll:0x275f60
    void UpdateOnRemove();               // src: client.dll:0x276260
    bool v116(int slot) override;        // src: slot 116, client.dll:0x276300
};
static_assert(offsetof(C_EnvLightProbeVolume, m_hLightProbeTexture) == 0x1498, "C_EnvLightProbeVolume::m_hLightProbeTexture");
static_assert(offsetof(C_EnvLightProbeVolume, m_bStartDisabled) == 0x14e0, "C_EnvLightProbeVolume::m_bStartDisabled");
static_assert(offsetof(C_EnvLightProbeVolume, m_pSceneLightProbeObject) == 0x14e8, "C_EnvLightProbeVolume::m_pSceneLightProbeObject");
static_assert(offsetof(C_EnvLightProbeVolume, m_bEnabled) == 0x14f1, "C_EnvLightProbeVolume::m_bEnabled");
static_assert(sizeof(C_EnvLightProbeVolume) == 5368, "C_EnvLightProbeVolume size");
