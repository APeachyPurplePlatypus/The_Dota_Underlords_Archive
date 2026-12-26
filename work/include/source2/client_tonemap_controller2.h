#pragma once
// src: RTTI .?AVC_TonemapController2@@, .?AVC_TonemapController2Alias_env_tonemap_controller2@@; schema
//      (C_TonemapController2 sizeof 0x4f8, 7 fields); inline constructors in the schema class ops client.dll:0x27ef70 /
//      0x27ee40 (seven floats = -1, one flag byte = 0).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_TonemapController2 : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    float m_flAutoExposureMin = -1.0f;            // +0x04d8
    float m_flAutoExposureMax = -1.0f;            // +0x04dc
    float m_flTonemapPercentTarget = -1.0f;       // +0x04e0
    float m_flTonemapPercentBrightPixels = -1.0f; // +0x04e4
    float m_flTonemapMinAvgLum = -1.0f;           // +0x04e8
    float m_flRate = -1.0f;                       // +0x04ec
    float m_flAccelerateExposureDown = -1.0f;     // +0x04f0
    bool m_bInitialized = false;                  // +0x04f4 guess: non-schema flag byte zeroed by the constructor
};
static_assert(offsetof(C_TonemapController2, m_flAutoExposureMin) == 0x4d8, "C_TonemapController2::m_flAutoExposureMin");
static_assert(offsetof(C_TonemapController2, m_bInitialized) == 0x4f4, "C_TonemapController2::m_bInitialized");
static_assert(sizeof(C_TonemapController2) == 0x4f8, "C_TonemapController2 size");

// aliased entity class (map class name env_tonemap_controller2): empty subclass with its own schema binding
class C_TonemapController2Alias_env_tonemap_controller2 : public C_TonemapController2 {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
