// src: RTTI CPoseController; schema (m_fCycleFrequency +0x450, m_fFModTimeOffset +0x458, m_fFModAmplitude +0x460)
// Input handlers reached through the CPoseController datadesc table (xref 0x8fffe5).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast (area recipe flags).
// guess: function names; the shared declaration has no Input* members, so these are file-local functions.
#include "include/pose_controller_inputs.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x901290 (107 B)
void PoseController_SetCycleFrequency(CPoseController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v < -10.0f) v = -10.0f;
    if (v > 10.0f) v = 10.0f;
    if (v != pThis->m_fCycleFrequency) {
        pThis->NetworkStateChanged(offsetof(CPoseController, m_fCycleFrequency), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fCycleFrequency = v;
    }
}

// server.dll:0x901370 (107 B)
void PoseController_SetFModTimeOffset(CPoseController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v < -1.0f) v = -1.0f;
    if (v > 1.0f) v = 1.0f;
    if (v != pThis->m_fFModTimeOffset) {
        pThis->NetworkStateChanged(offsetof(CPoseController, m_fFModTimeOffset), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fFModTimeOffset = v;
    }
}

// server.dll:0x901450 (106 B)
void PoseController_SetFModAmplitude(CPoseController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v < 0.0f) v = 0.0f;
    if (v > 10.0f) v = 10.0f;
    if (v != pThis->m_fFModAmplitude) {
        pThis->NetworkStateChanged(offsetof(CPoseController, m_fFModAmplitude), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fFModAmplitude = v;
    }
}
