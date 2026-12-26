// src: RTTI (.?AVC_EnvCombinedLightProbeVolume@@ in client.dll:0x265e90)
//      schema (work/schemas/client.dll.json C_EnvCombinedLightProbeVolume, sizeof 0x1600)
//      guess: method name UpdateColor
// Reconstructed C_EnvCombinedLightProbeVolume::UpdateColor (client.dll:0x265e90, 179 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/base_light_probe_volume.h"
#include "../../include/source2/itoolobject.h"

extern Vector ColorToLinearVector(const Color& color); // src: client.dll:0xae00b0

class CBaseCubemap_ColorView : public IToolObject {
public:
    uint8_t m_OpaqueHead[0x08];      // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque CBaseCubemap prefix
    void* m_hTexture;                // +0x10
    bool m_bCustomTexture;           // +0x18
    uint8_t m_OpaqueGap19[0x07];     // +0x19..+0x20 // RULE-EXCEPTION: filler-member, opaque alignment gap
    Vector m_vBoxMins;               // +0x20
    Vector m_vBoxMaxs;               // +0x2c
    uint64_t m_LightGroups;          // +0x38
    bool m_bMoveable;                // +0x40
    int32_t m_nHandshake;            // +0x44
    int32_t m_nEnvCubeMapArrayIndex; // +0x48
    int32_t m_nIndoorOutdoorLevel;   // +0x4c
    int32_t m_nBlurPassCount;        // +0x50
    uint8_t m_OpaqueGap54[0x04];     // +0x54..+0x58 // RULE-EXCEPTION: filler-member, opaque alignment gap
    bool m_bStartDisabled;           // +0x58
    int32_t m_nMode;                 // +0x5c
    uint8_t m_OpaqueMid[0x6c];       // +0x60..+0xcc // RULE-EXCEPTION: filler-member, opaque CBaseCubemap state
    Vector m_vLinearColor;           // +0xcc
    uint8_t m_OpaqueTail[0x08];      // +0xd8..+0xe0 // RULE-EXCEPTION: filler-member, opaque CBaseCubemap tail
};
static_assert(sizeof(CBaseCubemap_ColorView) == 0xe0, "CBaseCubemap_ColorView size");

class C_EnvCombinedLightProbeVolume : public C_BaseEntity, public CBaseCubemap_ColorView, public CBaseLightProbeVolume {
public:
    Color m_Color;                                       // +0x1578
    float m_flBrightness;                                // +0x157c
    uint8_t m_OpaqueProps[0x78];                         // +0x1580..+0x15f8 // RULE-EXCEPTION: filler-member, opaque schema fields
    bool m_bDirty;                                       // +0x15f8
    bool m_bEnabled;                                     // +0x15f9
    uint8_t m_nTailAlign[6];                             // +0x15fa..+0x1600

    void UpdateColor();
};
static_assert(offsetof(C_EnvCombinedLightProbeVolume, CBaseCubemap_ColorView::m_vLinearColor) == 0x5a4, "cubemap m_vLinearColor");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, CBaseLightProbeVolume::m_vLinearColor) == 0x618, "probe m_vLinearColor");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_Color) == 0x1578, "m_Color");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_flBrightness) == 0x157c, "m_flBrightness");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_bDirty) == 0x15f8, "m_bDirty");
static_assert(sizeof(C_EnvCombinedLightProbeVolume) == 0x1600, "C_EnvCombinedLightProbeVolume size");

static inline Vector ScaleVector(const Vector& v, float s) {
    return Vector(v.x * s, v.y * s, v.z * s);
}

void C_EnvCombinedLightProbeVolume::UpdateColor() {
    Vector vLin;
    float flScale = m_flBrightness;
    vLin = ColorToLinearVector(m_Color);
    CBaseCubemap_ColorView::m_vLinearColor = ScaleVector(vLin, flScale);
    flScale = m_flBrightness;
    vLin = ColorToLinearVector(m_Color);
    CBaseLightProbeVolume::m_vLinearColor = ScaleVector(vLin, flScale);
    m_bDirty = true;
}
