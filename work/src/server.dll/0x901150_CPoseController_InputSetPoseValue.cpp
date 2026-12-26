// src: RTTI CPoseController; str "InputSetPoseValue" (datadesc registration lea at server.dll:0x90059d)
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w164_pose_controller.h"

static inline float InputToFloat(const CPoseInputData& in) {
    if (in.m_Value.m_nFieldType == 0x22) // FIELD_FLOAT64
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// float helpers in the form of mathlib clamp / fpmin / fpmax
static inline float fpmin(float a, float b) { return (a < b) ? a : b; }
static inline float fpmax(float a, float b) { return (a > b) ? a : b; }
static inline float clamp(float val, float minVal, float maxVal) {
    val = fpmax(minVal, val);
    val = fpmin(maxVal, val);
    return val;
}

inline void CPoseController::SetPoseValue(float fValue) {
    m_fPoseValue.Set(clamp(fValue, 0.0f, 1.0f));
    // force a pose value change on the client
    m_bPoseValueParity.Set(!m_bPoseValueParity.Get());
    SetCurrentPose(m_fPoseValue.Get());
}

// server.dll:0x901150 (202 B)
void CPoseController::InputSetPoseValue(const CPoseInputData& inputdata) {
    SetPoseValue(InputToFloat(inputdata));
}
