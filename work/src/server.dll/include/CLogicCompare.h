#pragma once
// src: RTTI (.?AVCLogicCompare@@ in server.dll);
//      schema (work/schemas/server.dll.json: CLogicCompare, base CLogicalEntity, m_flInValue +0x440, m_flCompareValue +0x444);
//      str ("    Initial Value: %f", "    Compare Value: %f").
// Debug-overlay part of logic_compare; the four output fields are not touched here.

#include "../../../include/source2/server_info_visibility_box.h"

class CLogicCompare : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x885780

    float m_flInValue;      // +0x440
    float m_flCompareValue; // +0x444
};
static_assert(offsetof(CLogicCompare, m_flInValue) == 0x440, "CLogicCompare::m_flInValue");
static_assert(offsetof(CLogicCompare, m_flCompareValue) == 0x444, "CLogicCompare::m_flCompareValue");
