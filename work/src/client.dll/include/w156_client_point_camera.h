#pragma once
// src: schema work/schemas/client.dll.json C_PointCamera (sizeof 0x548, base C_BaseEntity 0x4d8);
//      RTTI .?AVC_PointCamera@@; str "ChangeFOV" (datadesc entry -> client.dll:0x28f4e0)
// Field types follow the Source point_camera entity (schema type hints for the floats read as uint32_t).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/client_entities.h"

// src: client.dll:0x25bd40 (C_BaseEntity think scheduling: entity, next think time, context name)
void FUN_25bd40(C_BaseEntity* pEntity, float flNextThinkTime, const char* pszContext);
// src: client.dll:0x25ba60 (C_BaseEntity think-function registration: entity, think function, time, context, extra)
void FUN_25ba60(C_BaseEntity* pEntity, void* pfnThink, float flNextThinkTime, const char* pszContext, void* pExtra);

struct inputdata_t; // source2/variant.h

class C_PointCamera : public C_BaseEntity {
public:
    float m_FOV;                    // +0x4d8
    float m_Resolution;             // +0x4dc
    bool m_bFogEnable;              // +0x4e0
    Color m_FogColor;               // +0x4e1
    float m_flFogStart;             // +0x4e8
    float m_flFogEnd;               // +0x4ec
    float m_flFogMaxDensity;        // +0x4f0
    bool m_bActive;                 // +0x4f4
    bool m_bUseScreenAspectRatio;   // +0x4f5
    float m_flAspectRatio;          // +0x4f8
    bool m_bNoSky;                  // +0x4fc
    float m_fBrightness;            // +0x500
    float m_flZFar;                 // +0x504
    float m_flZNear;                // +0x508
    float m_flOverrideShadowFarZ;   // +0x50c
    bool m_bDofEnabled;             // +0x510
    float m_flDofNearBlurry;        // +0x514
    float m_flDofNearCrisp;         // +0x518
    float m_flDofFarCrisp;          // +0x51c
    float m_flDofFarBlurry;         // +0x520
    float m_flDofTiltToGround;      // +0x524
    float m_flScreenWindowScale;    // +0x528
    float m_flFogStartMultiplier;   // +0x52c
    float m_flFogEndMultiplier;     // +0x530
    float m_TargetFOV;              // +0x534
    float m_DegreesPerSecond;       // +0x538
    bool m_bIsOn;                   // +0x53c
    C_PointCamera* m_pNext;         // +0x540

    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7: client.dll:0x28f300
    void UpdateOnRemove() override; // slot 10: client.dll:0x28f390

    void InputChangeFOV(inputdata_t& inputdata);     // src: client.dll:0x28f4e0 (data description 0x28f8f0)
    void InputSetOff(inputdata_t& inputdata);        // src: client.dll:0x28f7f0 (data description 0x28f8f0)
    void InputSetOnAndTurnOthersOff(inputdata_t& inputdata); // src: client.dll:0x28f750 (data description 0x28f8f0)
    void InputForceActive(inputdata_t& inputdata);   // src: client.dll:0x28f820 (data description 0x28f8f0)
    void InputForceInactive(inputdata_t& inputdata); // src: client.dll:0x28f8a0 (data description 0x28f8f0)
    void ChangeFOVThink(); // src: client.dll:0x28f660 (think registered by the "ChangeFOV" input at 0x28f4e0)
};
static_assert(offsetof(C_PointCamera, m_FOV) == 0x4d8, "C_PointCamera::m_FOV");
static_assert(offsetof(C_PointCamera, m_flFogStart) == 0x4e8, "C_PointCamera::m_flFogStart");
static_assert(offsetof(C_PointCamera, m_flAspectRatio) == 0x4f8, "C_PointCamera::m_flAspectRatio");
static_assert(offsetof(C_PointCamera, m_flDofNearBlurry) == 0x514, "C_PointCamera::m_flDofNearBlurry");
static_assert(offsetof(C_PointCamera, m_TargetFOV) == 0x534, "C_PointCamera::m_TargetFOV");
static_assert(offsetof(C_PointCamera, m_DegreesPerSecond) == 0x538, "C_PointCamera::m_DegreesPerSecond");
static_assert(offsetof(C_PointCamera, m_pNext) == 0x540, "C_PointCamera::m_pNext");
static_assert(sizeof(C_PointCamera) == 0x548, "C_PointCamera size");
