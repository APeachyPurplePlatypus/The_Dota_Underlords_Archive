// src: RTTI CColorCorrection; str "InputSetFadeOutDuration", "SetFadeOutDuration"
// Input handler reached through the CColorCorrection datadesc table (xref 0x806ad2, 0x914a10).
#include "include/w144_float_inputs.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x808140
void ColorCorrection_SetFadeOutDuration(CColorCorrection* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flFadeOutDuration) {
        pThis->NetworkStateChanged(offsetof(CColorCorrection, m_flFadeOutDuration), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFadeOutDuration = v;
    }
}
