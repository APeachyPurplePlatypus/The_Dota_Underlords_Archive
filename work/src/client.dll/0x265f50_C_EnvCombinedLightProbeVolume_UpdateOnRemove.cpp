// src: RTTI (.?AVC_EnvCombinedLightProbeVolume@@ in client.dll:0x265f50)
//      schema (work/schemas/client.dll.json C_EnvCombinedLightProbeVolume, sizeof 0x1600)
// Reconstructed C_EnvCombinedLightProbeVolume::UpdateOnRemove (client.dll:0x265f50, 200 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/base_light_probe_volume.h"
#include "../../include/source2/itoolobject.h"
#include "../../include/source2/interfaces/iscenesystem.h"

struct CCubemapSceneResource {
    int32_t m_nCubemapIndex;
    uint32_t m_nTailAlign;

    void DestroyResources(); // src: client.dll:0x268410
};

class CBaseCubemap_Layout : public IToolObject {
public:
    uint8_t m_OpaqueHead[0x08];        // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque CBaseCubemap prefix
    void* m_hTexture;                  // +0x10
    bool m_bCustomTexture;             // +0x18
    uint8_t m_OpaqueGap19[0x07];       // +0x19..+0x20 // RULE-EXCEPTION: filler-member, opaque alignment gap
    Vector m_vBoxMins;                 // +0x20
    Vector m_vBoxMaxs;                 // +0x2c
    uint64_t m_LightGroups;            // +0x38
    bool m_bMoveable;                  // +0x40
    int32_t m_nHandshake;              // +0x44
    int32_t m_nEnvCubeMapArrayIndex;   // +0x48
    int32_t m_nIndoorOutdoorLevel;     // +0x4c
    int32_t m_nBlurPassCount;          // +0x50
    uint8_t m_OpaqueGap54[0x04];       // +0x54..+0x58 // RULE-EXCEPTION: filler-member, opaque alignment gap
    bool m_bStartDisabled;             // +0x58
    int32_t m_nMode;                   // +0x5c
    uint8_t m_OpaqueMid[0x6c];         // +0x60..+0xcc // RULE-EXCEPTION: filler-member, opaque CBaseCubemap state
    Vector m_vecColor;                 // +0xcc
    CCubemapSceneResource m_CubemapResource; // +0xd8
};

struct CLightProbeVolumeVec {
    int32_t m_Size;
    uint32_t m_nAlign04;
    CBaseLightProbeVolume** m_pElements;

    int Find(CBaseLightProbeVolume* pVal) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_pElements[i] == pVal) {
                return i;
            }
        }
        return -1;
    }

    void FastRemove(int nIdx) {
        if (nIdx != m_Size - 1) {
            m_pElements[nIdx] = m_pElements[m_Size - 1];
        }
        --m_Size;
    }

    bool FindAndFastRemove(CBaseLightProbeVolume* pVal) {
        int nIdx = Find(pVal);
        if (nIdx != -1) {
            FastRemove(nIdx);
            return true;
        }
        return false;
    }
};

struct CLightProbeSystem {
    uint8_t m_Opaque00[0x60]; // +0x00..+0x60 // RULE-EXCEPTION: filler-member, opaque system prefix before volume vector (+0x60)
    CLightProbeVolumeVec m_vecVolumes; // +0x60
};
extern CLightProbeSystem* g_pLightProbeSystem; // src: client.dll:0x1184008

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
    CSceneObject* m_pSceneCubemapObj;                      // +0x15e8
    CSceneObject* m_pSceneLightProbeObj;                    // +0x15f0
    bool m_bDirty;                                       // +0x15f8
    bool m_bEnabled;                                     // +0x15f9
    uint8_t m_nTailAlign[6];                             // +0x15fa..+0x1600

    void BaseLightProbeUpdateOnRemove(); // src: client.dll:0x7c56c0
    void UpdateOnRemove();
};
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_CubemapResource) == 0x5b0, "m_CubemapResource");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_pSceneCubemapObj) == 0x15e8, "m_pSceneCubemapObj");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_pSceneLightProbeObj) == 0x15f0, "m_pSceneLightProbeObj");
static_assert(sizeof(C_EnvCombinedLightProbeVolume) == 0x1600, "C_EnvCombinedLightProbeVolume size");

void C_EnvCombinedLightProbeVolume::UpdateOnRemove() {
    BaseLightProbeUpdateOnRemove();
    m_CubemapResource.DestroyResources();
    g_pSceneSystem->DeleteSceneObject(m_pSceneCubemapObj);
    ISceneSystem* pSys = g_pSceneSystem;
    m_pSceneCubemapObj = nullptr;
    pSys->DeleteSceneObject(m_pSceneLightProbeObj);
    m_pSceneLightProbeObj = nullptr;
    g_pLightProbeSystem->m_vecVolumes.FindAndFastRemove(static_cast<CBaseLightProbeVolume*>(this));
}
