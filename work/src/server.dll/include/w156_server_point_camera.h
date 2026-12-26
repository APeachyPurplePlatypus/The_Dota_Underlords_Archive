#pragma once
// src: schema work/schemas/server.dll.json CPointCamera (sizeof 0x4b0, base CBaseEntity 0x440);
//      RTTI .?AVCPointCamera@@; str "InputChangeFOV" / "ChangeFOV" (datadesc entry -> server.dll:0x3d1bf0)
// Field types follow the Source point_camera entity (schema type hints for the floats read as uint32_t).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"
#include "w145_netvar.h"

class CPointCamera : public CBaseEntity {
public:
    CNetworkVarBase<float, CPointCamera, 0x440> m_FOV; // +0x440 (networked)
    float m_Resolution;             // +0x444
    bool m_bFogEnable;              // +0x448
    Color m_FogColor;               // +0x449
    float m_flFogStart;             // +0x450
    float m_flFogEnd;               // +0x454
    float m_flFogMaxDensity;        // +0x458
    bool m_bActive;                 // +0x45c
    bool m_bUseScreenAspectRatio;   // +0x45d
    float m_flAspectRatio;          // +0x460
    bool m_bNoSky;                  // +0x464
    float m_fBrightness;            // +0x468
    float m_flZFar;                 // +0x46c
    float m_flZNear;                // +0x470
    float m_flOverrideShadowFarZ;   // +0x474
    bool m_bDofEnabled;             // +0x478
    float m_flDofNearBlurry;        // +0x47c
    float m_flDofNearCrisp;         // +0x480
    float m_flDofFarCrisp;          // +0x484
    float m_flDofFarBlurry;         // +0x488
    float m_flDofTiltToGround;      // +0x48c
    float m_flScreenWindowScale;    // +0x490
    float m_flFogStartMultiplier;   // +0x494
    float m_flFogEndMultiplier;     // +0x498
    float m_TargetFOV;              // +0x49c
    float m_DegreesPerSecond;       // +0x4a0
    bool m_bIsOn;                   // +0x4a4
    CPointCamera* m_pNext;          // +0x4a8

    void ChangeFOVThink(); // src: server.dll:0x3d1d70 (think registered by InputChangeFOV at 0x3d1bf0)
};
static_assert(offsetof(CPointCamera, m_FOV) == 0x440, "CPointCamera::m_FOV");
static_assert(offsetof(CPointCamera, m_flFogStart) == 0x450, "CPointCamera::m_flFogStart");
static_assert(offsetof(CPointCamera, m_flDofNearBlurry) == 0x47c, "CPointCamera::m_flDofNearBlurry");
static_assert(offsetof(CPointCamera, m_TargetFOV) == 0x49c, "CPointCamera::m_TargetFOV");
static_assert(offsetof(CPointCamera, m_pNext) == 0x4a8, "CPointCamera::m_pNext");
static_assert(sizeof(CPointCamera) == 0x4b0, "CPointCamera size");
