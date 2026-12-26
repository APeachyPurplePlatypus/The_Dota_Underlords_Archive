#pragma once
// src: input payload layout read from client.dll:0x27ec80..0x27ee00 and 0x742650 (same shape as server.dll Input* handlers)
#include <stddef.h>
#include <stdint.h>

struct CClientInputValue {
    union {
        float m_flValue;
        double m_dValue;
        int32_t m_nValue;
    };
    uint16_t m_nFieldType; // +0x08
    uint16_t m_nFlags;     // +0x0a
};
struct CClientInputData {
    void* m_pActivator;        // +0x00
    void* m_pCaller;           // +0x08
    CClientInputValue m_Value; // +0x10
};
static_assert(offsetof(CClientInputData, m_Value) == 0x10, "CClientInputData::m_Value");
static_assert(offsetof(CClientInputValue, m_nFieldType) == 0x08, "CClientInputValue::m_nFieldType");

enum { CLIENT_FIELD_TYPE_FLOAT64 = 0x22 };

// src: client.dll:0x280720 (variant -> float conversion; returns false when the value has no float form)
bool FUN_280720(const CClientInputValue* pValue, float* pOut);
