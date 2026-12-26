// src: RTTI CColorCorrection; str "InputSetFadeInDuration", "SetFadeInDuration"
// Input handler reached through the CColorCorrection datadesc table (xref 0x806ad2).
#include "include/w144_float_inputs.h"

// server.dll:0x8080e0
void ColorCorrection_SetFadeInDuration(CColorCorrection* pThis, const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (v != pThis->m_flFadeInDuration) {
        pThis->NetworkStateChanged(offsetof(CColorCorrection, m_flFadeInDuration), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFadeInDuration = v;
    }
}
