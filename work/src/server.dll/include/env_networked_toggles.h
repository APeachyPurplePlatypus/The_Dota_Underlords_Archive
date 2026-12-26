#pragma once
// src: RTTI CEnvSky, CEnvCubemapFog, CEnvVolumetricFogVolume, CPostProcessController;
//      schema (server.dll.json): CEnvSky 0x680 (base CBaseModelEntity 0x638), CEnvCubemapFog 0x470,
//      CEnvVolumetricFogVolume 0x470, CPostProcessController 0x468 (base CBaseEntity 0x440);
//      str "InputEnable"/"Enable", "InputDisable"/"Disable" (datadesc of CEnvCubemapFog @0x3b4b40, CEnvVolumetricFogVolume @0x3c9380)
// Fields listed up to the last one used; the toggled state flags are networked variables (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"

struct ResourceBinding_t;     // src: Source 2 resource system (opaque)
template <class T>
class CStrongHandle {         // src: Source 2 strong resource handle (one binding pointer)
public:
    const ResourceBinding_t* m_pBinding;
};
struct InfoForResourceTypeIMaterial2;
struct InfoForResourceTypeCTextureBase;

// ---- CEnvSky (schema: sizeof 0x680, base CBaseModelEntity) ----
class CEnvSky : public CBaseModelEntity {
public:
    typedef CEnvSky ThisClass;
    void Spawn(CEntityKeyValues* pKV); // vtable slot 7

    CStrongHandle<InfoForResourceTypeIMaterial2> m_hSkyMaterial; // src: schema +0x638
    bool m_bStartDisabled;                                       // src: schema +0x640
    Color m_vTintColor;                                          // src: schema +0x641
    int32_t m_nFogType;                                          // src: schema +0x648
    float m_flFogMinStart;                                       // src: schema +0x64c
    float m_flFogMinEnd;                                         // src: schema +0x650
    float m_flFogMaxStart;                                       // src: schema +0x654
    float m_flFogMaxEnd;                                         // src: schema +0x658
    CNetworkVar(bool, m_bEnabled);                               // src: schema +0x65c
};
static_assert(offsetof(CEnvSky, m_bStartDisabled) == 0x640, "CEnvSky::m_bStartDisabled");
static_assert(offsetof(CEnvSky, m_nFogType) == 0x648, "CEnvSky::m_nFogType");
static_assert(offsetof(CEnvSky, m_bEnabled) == 0x65c, "CEnvSky::m_bEnabled");

// ---- CEnvCubemapFog (schema: sizeof 0x470, base CBaseEntity) ----
class CEnvCubemapFog : public CBaseEntity {
public:
    typedef CEnvCubemapFog ThisClass;
    void Spawn(CEntityKeyValues* pKV);         // vtable slot 7
    void InputEnable(inputdata_t& inputdata);  // src: str "InputEnable"
    void InputDisable(inputdata_t& inputdata); // src: str "InputDisable"

    float m_flEndDistance;         // src: schema +0x440
    float m_flStartDistance;       // src: schema +0x444
    float m_flFogFalloffExponent;  // src: schema +0x448
    float m_flFogHeightWidth;      // src: schema +0x44c
    float m_flFogHeightStart;      // src: schema +0x450
    float m_flFogHeightExponent;   // src: schema +0x454
    float m_flLODBias;             // src: schema +0x458
    CNetworkVar(bool, m_bActive);  // src: schema +0x45c
    bool m_bStartDisabled;         // src: schema +0x45d
};
static_assert(offsetof(CEnvCubemapFog, m_bActive) == 0x45c, "CEnvCubemapFog::m_bActive");
static_assert(offsetof(CEnvCubemapFog, m_bStartDisabled) == 0x45d, "CEnvCubemapFog::m_bStartDisabled");

// ---- CEnvVolumetricFogVolume (schema: sizeof 0x470, base CBaseEntity) ----
class CEnvVolumetricFogVolume : public CBaseEntity {
public:
    typedef CEnvVolumetricFogVolume ThisClass;
    void Spawn(CEntityKeyValues* pKV);         // vtable slot 7
    void InputEnable(inputdata_t& inputdata);  // src: str "InputEnable"
    void InputDisable(inputdata_t& inputdata); // src: str "InputDisable"

    CNetworkVar(bool, m_bActive);  // src: schema +0x440
    Vector m_vBoxMins;             // src: schema +0x444
    Vector m_vBoxMaxs;             // src: schema +0x450
    bool m_bStartDisabled;         // src: schema +0x45c
};
static_assert(offsetof(CEnvVolumetricFogVolume, m_bActive) == 0x440, "CEnvVolumetricFogVolume::m_bActive");
static_assert(offsetof(CEnvVolumetricFogVolume, m_bStartDisabled) == 0x45c, "CEnvVolumetricFogVolume::m_bStartDisabled");

// ---- CPostProcessController (schema: sizeof 0x468, base CBaseEntity) ----
class CPostProcessController : public CBaseEntity {
public:
    typedef CPostProcessController ThisClass;
    void Spawn(CEntityKeyValues* pKV); // vtable slot 7

    float m_fLocalContrastStrength;     // src: schema +0x440
    float m_fLocalContrastEdgeStrength; // src: schema +0x444
    float m_fVignetteStart;             // src: schema +0x448
    float m_fVignetteEnd;               // src: schema +0x44c
    float m_fVignetteBlurStrength;      // src: schema +0x450
    float m_fFadeToBlackStrength;       // src: schema +0x454
    float m_fGrainStrength;             // src: schema +0x458
    float m_fTopVignetteStrength;       // src: schema +0x45c
    float m_fFadeTime;                  // src: schema +0x460
    CNetworkVar(bool, m_bMaster);       // src: schema +0x464
};
static_assert(offsetof(CPostProcessController, m_fFadeTime) == 0x460, "CPostProcessController::m_fFadeTime");
static_assert(offsetof(CPostProcessController, m_bMaster) == 0x464, "CPostProcessController::m_bMaster");
