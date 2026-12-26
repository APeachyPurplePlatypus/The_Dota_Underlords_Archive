#pragma once
// Float-valued entity inputs / setters (server.dll float-compare wave, second sweep).
// Layouts from schema (work/schemas/server.dll.json), fields listed up to the last one used.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/server_model_point_entity.h"
#include "pose_controller_inputs.h"

// src: RTTI CPathParticleRope; schema (0x520, base CBaseEntity 0x440)
class CPathParticleRope : public CBaseEntity {
public:
    uint32_t m_bStartActive;               // +0x440
    float m_flMaxSimulationTime;           // +0x444
    CUtlSymbolLarge m_iszEffectName;       // +0x448
    CUtlVector<CUtlSymbolLarge> m_PathNodes_Name; // +0x450
    float m_flParticleSpacing;             // +0x468
    float m_flSlack;                       // +0x46c
    float m_flRadius;                      // +0x470

    void InputSetRadius(const CEntityInputData& in);   // src: str "InputSetRadius"
};
static_assert(offsetof(CPathParticleRope, m_iszEffectName) == 0x448, "m_iszEffectName");
static_assert(offsetof(CPathParticleRope, m_PathNodes_Name) == 0x450, "m_PathNodes_Name");
static_assert(offsetof(CPathParticleRope, m_flRadius) == 0x470, "m_flRadius");

// src: RTTI CPostProcessController; schema (0x468, base CBaseEntity 0x440); schema types the fields uint32_t, the handlers use them as float
class CPostProcessController : public CBaseEntity {
public:
    float m_fLocalContrastStrength;     // +0x440
    float m_fLocalContrastEdgeStrength; // +0x444
    float m_fVignetteStart;             // +0x448
    float m_fVignetteEnd;               // +0x44c
    float m_fVignetteBlurStrength;      // +0x450

    void InputSetVignetteBlurStrength(const CEntityInputData& in);   // src: str "InputSetVignetteBlurStrength"
};
static_assert(offsetof(CPostProcessController, m_fVignetteBlurStrength) == 0x450, "m_fVignetteBlurStrength");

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
    float m_flQuadraticAttenuation;  // +0x65c
    bool m_bVolumetric;              // +0x660
    float m_flNoiseStrength;         // +0x664
    float m_flFlashlightTime;        // +0x668
    int32_t m_nNumPlanes;            // +0x66c
    float m_flPlaneOffset;           // +0x670
    float m_flVolumetricIntensity;   // +0x674
    float m_flColorTransitionTime;   // +0x678
    float m_flAmbient;               // +0x67c

    void InputSetAmbient(const CEntityInputData& in);          // src: str "InputSetAmbient"
    void SetQuadraticAttenuation(float flAtten);               // src: VScript setter beside SetLinearAttenuation
};
static_assert(offsetof(CEnvProjectedTexture, m_hTargetEntity) == 0x638, "m_hTargetEntity");
static_assert(offsetof(CEnvProjectedTexture, m_flQuadraticAttenuation) == 0x65c, "m_flQuadraticAttenuation");
static_assert(offsetof(CEnvProjectedTexture, m_flAmbient) == 0x67c, "m_flAmbient");

// src: RTTI CTonemapController2; schema (0x460, base CBaseEntity 0x440); schema span of the last field is 8, the setter at +0x458 stores a float
class CTonemapController2 : public CBaseEntity {
public:
    float m_flAutoExposureMin;            // +0x440
    float m_flAutoExposureMax;            // +0x444
    float m_flTonemapPercentTarget;       // +0x448
    float m_flTonemapPercentBrightPixels; // +0x44c
    float m_flTonemapMinAvgLum;           // +0x450
    float m_flRate;                       // +0x454
    float m_flAccelerateExposureDown;     // +0x458

    void FUN_003c0410(const CEntityInputData& in);   // input handler for m_flTonemapPercentTarget, name unknown
    void FUN_003c05d0(const CEntityInputData& in);   // input handler for m_flAccelerateExposureDown, name unknown
};
static_assert(offsetof(CTonemapController2, m_flTonemapPercentTarget) == 0x448, "m_flTonemapPercentTarget");
static_assert(offsetof(CTonemapController2, m_flAccelerateExposureDown) == 0x458, "m_flAccelerateExposureDown");

// src: server.dll:0x3c2130 (variant value to float conversion shared by the Tonemap/Fog float inputs; 530 B, not yet matched)
bool FUN_003c2130(const CEntityInputValue* pValue, float* pOut);
