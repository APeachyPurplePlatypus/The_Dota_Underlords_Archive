#pragma once
// Float-valued entity inputs (server.dll float-compare wave). Layouts from schema (work/schemas/server.dll.json),
// every field listed up to the last one used.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "pose_controller_inputs.h"

// src: RTTI CColorCorrection; schema (0x580, base CBaseEntity 0x440)
class CColorCorrection : public CBaseEntity {
public:
    float m_flFadeInDuration;   // +0x440
    float m_flFadeOutDuration;  // +0x444
};
static_assert(offsetof(CColorCorrection, m_flFadeInDuration) == 0x440, "m_flFadeInDuration");
static_assert(offsetof(CColorCorrection, m_flFadeOutDuration) == 0x444, "m_flFadeOutDuration");

// src: RTTI CPostProcessController; schema (0x468, base CBaseEntity 0x440); schema types the fields uint32_t, the handlers use them as float
class CPostProcessController : public CBaseEntity {
public:
    float m_fLocalContrastStrength;     // +0x440
    float m_fLocalContrastEdgeStrength; // +0x444
    float m_fVignetteStart;             // +0x448
    float m_fVignetteEnd;               // +0x44c
    float m_fVignetteBlurStrength;      // +0x450
    float m_fFadeToBlackStrength;       // +0x454
};
static_assert(offsetof(CPostProcessController, m_fFadeToBlackStrength) == 0x454, "m_fFadeToBlackStrength");
