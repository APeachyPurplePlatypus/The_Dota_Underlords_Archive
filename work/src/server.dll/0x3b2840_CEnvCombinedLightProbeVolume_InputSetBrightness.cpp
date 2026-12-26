// src: RTTI (.?AVCEnvCombinedLightProbeVolume@@, bases CBaseEntity +0x0, CBaseCubemap +0x440,
//      CBaseLightProbeVolume +0x520);
//      schema (work/schemas/server.dll.json: CEnvCombinedLightProbeVolume sizeof 0x1568,
//      m_Color +0x14e0, m_flBrightness +0x14e4, m_bStartDisabled +0x1548, m_bEnabled +0x1561).
//      server.dll:0x3b2840 (266 B) CEnvCombinedLightProbeVolume::InputSetBrightness.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/client_lightprobe.h"
#undef CNetworkVar
#include "include/networkvar.h"

extern bool VariantToFloat(const CVariant* pValue, float* pOut);     // src: guess - server.dll:0x3c2130
extern Vector SrgbColorToLinearVector(const Color& c);               // src: server.dll:0xb8fce0

struct EntInputRecord_t {
    CEntityInstance* m_pActivator;  // +0x00
    CEntityInstance* m_pCaller;     // +0x08
    void* m_pContext;               // +0x10
    const CVariant* m_pValue;       // +0x18
    int32_t m_nOutputID;            // +0x20
};
static_assert(offsetof(EntInputRecord_t, m_pValue) == 0x18, "EntInputRecord_t::m_pValue");

inline Vector Vector::operator*(float fl) const {
    return Vector(x * fl, y * fl, z * fl);
}

inline float InputFloat(const CVariant* pVar) {
    float flValue = 0.0f;
    VariantToFloat(pVar, &flValue);
    return flValue;
}

class CEnvCombinedLightProbeVolume : public CBaseEntity, public CBaseCubemap, public CBaseLightProbeVolume {
public:
    typedef CEnvCombinedLightProbeVolume ThisClass;

    Color m_Color;                                                              // +0x14e0
    CNetworkVar(float, m_flBrightness);                                         // +0x14e4
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hCubemapTexture;           // +0x14e8
    bool m_bCustomCubemapTexture;                                               // +0x14f0
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeTexture;        // +0x14f8
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightIndicesTexture; // +0x1500
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightScalarsTexture; // +0x1508
    Vector m_vBoxMins;                                                          // +0x1510
    Vector m_vBoxMaxs;                                                          // +0x151c
    uint64_t m_LightGroups;                                                     // +0x1528
    bool m_bMoveable;                                                           // +0x1530
    int32_t m_nHandshake;                                                       // +0x1534
    int32_t m_nEnvCubeMapArrayIndex;                                            // +0x1538
    int32_t m_nIndoorOutdoorLevel;                                              // +0x153c
    int32_t m_nHmdBrightnessLevel;                                              // +0x1540
    int32_t m_nGgxCubemapBlurAccumulationPassCount;                             // +0x1544
    bool m_bStartDisabled;                                                      // +0x1548
    void* m_pEnvMap;                                                            // +0x1550
    void* m_pLightProbeVolume;                                                  // +0x1558
    bool m_bDirty;                                                              // +0x1560
    bool m_bEnabled;                                                            // +0x1561

    void UpdateLinearColor();
    void InputSetBrightness(const EntInputRecord_t& inputdata); // src: guess - server.dll:0x3b2840 (266 B)
};
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_Color) == 0x14e0, "m_Color");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_flBrightness) == 0x14e4, "m_flBrightness");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_bDirty) == 0x1560, "m_bDirty");
static_assert(offsetof(CEnvCombinedLightProbeVolume, m_bEnabled) == 0x1561, "m_bEnabled");
static_assert(sizeof(CEnvCombinedLightProbeVolume) == 0x1568, "CEnvCombinedLightProbeVolume size");

void CEnvCombinedLightProbeVolume::UpdateLinearColor() {
    CBaseCubemap::m_vecColor = SrgbColorToLinearVector(m_Color) * m_flBrightness.Get();
    CBaseLightProbeVolume::m_vLinearColor = SrgbColorToLinearVector(m_Color) * m_flBrightness.Get();
    m_bDirty = true;
}

// server.dll:0x3b2840 (266 B)
void CEnvCombinedLightProbeVolume::InputSetBrightness(const EntInputRecord_t& inputdata) {
    m_flBrightness = InputFloat(inputdata.m_pValue);
    UpdateLinearColor();
}
