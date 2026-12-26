#pragma once
// src: RTTI (.?AVCFilterProximity@@ in server.dll); schema (work/schemas/server.dll.json: 0x4a0, 1 field, base CBaseFilter);
//      initial value: the constructor expanded in the schema class operation server.dll:0x43b6c0.
#include "server_filter_multiple.h"

class CFilterProximity : public CBaseFilter {
public:
    float m_flRadius = 0.0f; // +0x498
};
static_assert(offsetof(CFilterProximity, m_flRadius) == 0x498, "CFilterProximity::m_flRadius");
static_assert(sizeof(CFilterProximity) == 0x4a0, "CFilterProximity size");
