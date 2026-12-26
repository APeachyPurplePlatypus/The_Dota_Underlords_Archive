#pragma once
// src: RTTI CPoseController; input handler argument layout read from server.dll:0x901220..0x901450
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_pose_controller.h"

// Input payload as the entity I/O system hands it to Input* handlers:
// value at +0x10, field type at +0x18 (0x01 = float, 0x22 = double).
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
