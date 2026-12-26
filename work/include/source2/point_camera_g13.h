#pragma once
// src: RTTI (.?AVCPointCamera@@ in server.dll);
//      schema (work/schemas/server.dll.json: CPointCamera sizeof 1200 [28 fields]);
//      disasm server.dll:0x3d1b50 (110 B);
//      reads frozen source2/server_entities.h read-only.
// Canonical Source 2 CPointCamera header.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

extern bool IsPointCameraMainSpawnGroup(uint32_t hSpawnGroup); // src: server.dll:0x790a00

class CPointCamera : public CBaseEntity {
public:
    CPointCamera(); // server.dll:0x3d1880
    float m_FOV;                      // +0x440
    float m_Resolution;               // +0x444
    bool m_bFogEnable;                // +0x448
    Color m_FogColor;                 // +0x449
    float m_flFogStart;               // +0x450
    float m_flFogEnd;                 // +0x454
    float m_flFogMaxDensity;          // +0x458
    bool m_bActive;                   // +0x45c
    bool m_bUseScreenAspectRatio;     // +0x45d
    float m_flAspectRatio;            // +0x460
    bool m_bNoSky;                    // +0x464
    float m_fBrightness;              // +0x468
    float m_flZFar;                   // +0x46c
    float m_flZNear;                  // +0x470
    float m_flOverrideShadowFarZ;     // +0x474
    bool m_bDofEnabled;               // +0x478
    float m_flDofNearBlurry;          // +0x47c
    float m_flDofNearCrisp;           // +0x480
    float m_flDofFarCrisp;            // +0x484
    float m_flDofFarBlurry;           // +0x488
    float m_flDofTiltToGround;        // +0x48c
    float m_flScreenWindowScale;      // +0x490
    float m_flFogStartMultiplier;     // +0x494
    float m_flFogEndMultiplier;       // +0x498
    float m_TargetFOV;                // +0x49c
    float m_DegreesPerSecond;         // +0x4a0
    bool m_bIsOn;                     // +0x4a4
    CPointCamera* m_pNext;            // +0x4a8

    void BaseCameraUpdateOnRemove();  // src: server.dll:0x7d5ab0
    void UpdateOnRemoveCamera();      // src: server.dll:0x3d1b50 (110 B)
    void InputChangeFOV(inputdata_t& inputdata); // src: server.dll:0x3d1bf0 (380 B; str "InputChangeFOV")
    void ChangeFOVThink();            // src: server.dll:0x3d1d70 (think registered by InputChangeFOV)
};
static_assert(offsetof(CPointCamera, m_FOV) == 0x440, "CPointCamera::m_FOV");
static_assert(offsetof(CPointCamera, m_bActive) == 0x45c, "CPointCamera::m_bActive");
static_assert(offsetof(CPointCamera, m_bIsOn) == 0x4a4, "CPointCamera::m_bIsOn");
static_assert(offsetof(CPointCamera, m_pNext) == 0x4a8, "CPointCamera::m_pNext");
static_assert(sizeof(CPointCamera) == 1200, "CPointCamera size");

extern CPointCamera* g_pServerPointCameras; // src: server.dll:0x12a7e48
