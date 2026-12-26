#pragma once
// Float-valued entity inputs / setters (server.dll float-compare wave).
// Layouts from schema (work/schemas/server.dll.json), fields listed up to the last one used.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/server_model_point_entity.h"
#include "pose_controller_inputs.h"

// src: RTTI CEnvProjectedTexture; schema (0x7a0, base CModelPointEntity 0x638)
class CEnvProjectedTexture : public CModelPointEntity {
public:
    CBaseHandle m_hTargetEntity;     // +0x638
    bool m_bState;                   // +0x63c
    bool m_bAlwaysUpdate;            // +0x63d
    float m_flLightFOV;              // +0x640
    bool m_bEnableShadows;           // +0x644
    bool m_bSimpleProjection;        // +0x645
    bool m_bLightOnlyTarget;         // +0x646
    bool m_bLightWorld;              // +0x647
    bool m_bCameraSpace;             // +0x648
    float m_flBrightnessScale;       // +0x64c
    uint32_t m_LightColor;           // +0x650
    float m_flIntensity;             // +0x654
    float m_flLinearAttenuation;     // +0x658

    void InputSetLightIntensity(const CEntityInputData& in);   // src: str "InputSetLightIntensity"
    void SetLinearAttenuation(float flAtten);                  // src: str "flAtten"
};
static_assert(offsetof(CEnvProjectedTexture, m_hTargetEntity) == 0x638, "m_hTargetEntity");
static_assert(offsetof(CEnvProjectedTexture, m_flLightFOV) == 0x640, "m_flLightFOV");
static_assert(offsetof(CEnvProjectedTexture, m_flBrightnessScale) == 0x64c, "m_flBrightnessScale");
static_assert(offsetof(CEnvProjectedTexture, m_flIntensity) == 0x654, "m_flIntensity");
static_assert(offsetof(CEnvProjectedTexture, m_flLinearAttenuation) == 0x658, "m_flLinearAttenuation");

// src: RTTI CEnvVolumetricFogController; schema (0x4c0, base CBaseEntity 0x440)
class CEnvVolumetricFogController : public CBaseEntity {
public:
    float m_flScattering;            // +0x440
    float m_flAnisotropy;            // +0x444
    float m_flFadeSpeed;             // +0x448

    void InputSetFadeSpeed(const CEntityInputData& in);        // src: str "InputSetFadeSpeed"
};
static_assert(offsetof(CEnvVolumetricFogController, m_flFadeSpeed) == 0x448, "m_flFadeSpeed");

// src: RTTI CPostProcessController; schema (0x468, base CBaseEntity 0x440); schema types the fields uint32_t, the setters use them as float
class CPostProcessController : public CBaseEntity {
public:
    float m_fLocalContrastStrength;     // +0x440
    float m_fLocalContrastEdgeStrength; // +0x444
    float m_fVignetteStart;             // +0x448
    float m_fVignetteEnd;               // +0x44c

    void InputSetVignetteEnd(const CEntityInputData& in);      // src: str "InputSetVignetteEnd"
};
static_assert(offsetof(CPostProcessController, m_fVignetteEnd) == 0x44c, "m_fVignetteEnd");
