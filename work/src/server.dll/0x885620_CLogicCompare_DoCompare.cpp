// src: str "CLogicCompare" (0x885090 DataDesc), public Source SDK game/server/logicentities.cpp CLogicCompare::DoCompare
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/server_entities.h"
#include "source2/entity_io.h"

// Note: shared variant.h's CVariantBase::SetFloat writes m_flValue before m_type; shipped
// CVariantBase::operator=(float) sets m_type = FIELD_FLOAT32 before m_flValue, which controls
// store scheduling in the merged tail block of CLogicCompare::DoCompare.
inline void SetVariantFloat(CVariant& var, float flValue) {
    var.Clear();
    var.m_type = FIELD_FLOAT32;
    var.m_flValue = flValue;
}

inline void SetFloatOutput(CEntityOutputTemplate<float>& output, float flValue, CEntityInstance* pActivator, CEntityInstance* pCaller) {
    SetVariantFloat(output.m_Value, flValue);
    output.FireOutputInternal(pActivator, pCaller, &output.m_Value, 0.0f);
}

class CLogicCompare : public CLogicalEntity {
public:
    void DoCompare(CEntityInstance* pActivator, float flInValue); // src: server.dll:0x885620

    float m_flInValue;                            // +0x440
    float m_flCompareValue;                       // +0x444
    CEntityOutputTemplate<float> m_OnLessThan;    // +0x448
    CEntityOutputTemplate<float> m_OnEqualTo;     // +0x470
    CEntityOutputTemplate<float> m_OnNotEqualTo;  // +0x498
    CEntityOutputTemplate<float> m_OnGreaterThan; // +0x4c0
};
static_assert(offsetof(CLogicCompare, m_flInValue) == 0x440, "CLogicCompare::m_flInValue");
static_assert(offsetof(CLogicCompare, m_flCompareValue) == 0x444, "CLogicCompare::m_flCompareValue");
static_assert(offsetof(CLogicCompare, m_OnLessThan) == 0x448, "CLogicCompare::m_OnLessThan");
static_assert(offsetof(CLogicCompare, m_OnEqualTo) == 0x470, "CLogicCompare::m_OnEqualTo");
static_assert(offsetof(CLogicCompare, m_OnNotEqualTo) == 0x498, "CLogicCompare::m_OnNotEqualTo");
static_assert(offsetof(CLogicCompare, m_OnGreaterThan) == 0x4c0, "CLogicCompare::m_OnGreaterThan");
static_assert(sizeof(CLogicCompare) == 0x4e8, "CLogicCompare size");

// server.dll:0x885620 (341 B)
void CLogicCompare::DoCompare(CEntityInstance* pActivator, float flInValue) {
    if (flInValue == m_flCompareValue) {
        SetFloatOutput(m_OnEqualTo, flInValue, pActivator, this);
    } else {
        SetFloatOutput(m_OnNotEqualTo, flInValue, pActivator, this);
        if (flInValue > m_flCompareValue) {
            SetFloatOutput(m_OnGreaterThan, flInValue, pActivator, this);
        } else {
            SetFloatOutput(m_OnLessThan, flInValue, pActivator, this);
        }
    }
}
