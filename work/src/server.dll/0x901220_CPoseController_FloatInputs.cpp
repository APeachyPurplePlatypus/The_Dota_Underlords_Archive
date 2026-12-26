// src: RTTI CPoseController; str "SetInterpolationTime", "SetFModRate"
// Input handlers reached through the CPoseController datadesc table (xref 0x8fffe5).
#include "include/pose_controller_inputs.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x901220
void PoseController_SetInterpolationTime(CPoseController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v < 0.0f) v = 0.0f;
    if (v > 10.0f) v = 10.0f;
    if (v != pThis->m_fInterpolationDuration) {
        pThis->NetworkStateChanged(offsetof(CPoseController, m_fInterpolationDuration), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fInterpolationDuration = v;
    }
}

// server.dll:0x9013e0
void PoseController_SetFModRate(CPoseController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v < -10.0f) v = -10.0f;
    if (v > 10.0f) v = 10.0f;
    if (v != pThis->m_fFModRate) {
        pThis->NetworkStateChanged(offsetof(CPoseController, m_fFModRate), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fFModRate = v;
    }
}
