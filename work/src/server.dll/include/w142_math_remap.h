#pragma once
// src: RTTI CMathRemap; schema (work/schemas/server.dll.json: CMathRemap 0x520, base CLogicalEntity 0x440)
#include "../../../include/source2/server_multi_light_proxy.h"
#include "../../../include/source2/entity_io.h"

// src: public Source SDK game/server/logicentities.cpp SF_MATH_REMAP_*
enum { SF_MATH_REMAP_IGNORE_OUT_OF_RANGE = 1, SF_MATH_REMAP_CLAMP_OUTPUT_TO_RANGE = 2 };

class CMathRemap : public CLogicalEntity {
public:
    float m_flInMin;      // +0x440
    float m_flInMax;      // +0x444
    float m_flOut1;       // +0x448
    float m_flOut2;       // +0x44c
    float m_flOldInValue; // +0x450
    bool m_bEnabled;      // +0x454 (schema span 4)

    CEntityOutputTemplate<float> m_OutValue; // +0x458
    CEntityIOOutput m_OnRoseAboveMin;        // +0x480
    CEntityIOOutput m_OnRoseAboveMax;        // +0x4a8
    CEntityIOOutput m_OnFellBelowMin;        // +0x4d0
    CEntityIOOutput m_OnFellBelowMax;        // +0x4f8

    void Spawn(CEntityKeyValues* pKV); // server.dll:0x880a30
    void InputValue(inputdata_t& inputdata); // server.dll:0x880b50 (data description 0x8803c0)
};
static_assert(offsetof(CMathRemap, m_flInMin) == 0x440, "m_flInMin");
static_assert(offsetof(CMathRemap, m_flInMax) == 0x444, "m_flInMax");
static_assert(offsetof(CMathRemap, m_bEnabled) == 0x454, "m_bEnabled");
static_assert(offsetof(CMathRemap, m_OnFellBelowMax) == 0x4f8, "m_OnFellBelowMax");
static_assert(sizeof(CMathRemap) == 0x520, "CMathRemap size");
