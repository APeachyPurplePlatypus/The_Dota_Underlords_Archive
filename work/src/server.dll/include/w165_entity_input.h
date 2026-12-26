#pragma once
// src: entity input handler argument layout read from server.dll:0x901220..0x901450 (value at +0x10, field type at +0x18).
// Same definitions as pose_controller_inputs.h, which cannot be included next to an own CPoseController declaration
// because it pulls in the shared server_pose_controller.h.
#include <stddef.h>
#include <stdint.h>

struct CEntityInputValue {
    union {
        float m_flValue;
        double m_dValue;
        int32_t m_nValue;
    };
    uint16_t m_nFieldType; // +0x08
    uint16_t m_nFlags;     // +0x0a
};
struct CEntityInputData {
    void* m_pActivator;       // +0x00
    void* m_pCaller;          // +0x08
    CEntityInputValue m_Value;// +0x10
};
static_assert(offsetof(CEntityInputData, m_Value) == 0x10, "CEntityInputData::m_Value");
static_assert(offsetof(CEntityInputValue, m_nFieldType) == 0x08, "CEntityInputValue::m_nFieldType");

enum { FIELD_TYPE_FLOAT32 = 0x01, FIELD_TYPE_FLOAT64 = 0x22 };

// Value of a float input (doubles are narrowed).
inline float InputValueFloat(const CEntityInputValue& value) {
    return (value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)value.m_dValue : value.m_flValue;
}
