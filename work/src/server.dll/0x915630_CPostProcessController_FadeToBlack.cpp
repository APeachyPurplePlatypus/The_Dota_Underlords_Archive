// src: RTTI CPostProcessController; str "InputSetFadeToBlackStrength", "SetFadeToBlackStrength"
// Input handler reached through the CPostProcessController datadesc table (xref 0x914a10).
#include "include/w144_float_inputs.h"

// server.dll:0x915630
void PostProcessController_SetFadeToBlackStrength(CPostProcessController* pThis, const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (v != pThis->m_fFadeToBlackStrength) {
        pThis->NetworkStateChanged(offsetof(CPostProcessController, m_fFadeToBlackStrength), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fFadeToBlackStrength = v;
    }
}
