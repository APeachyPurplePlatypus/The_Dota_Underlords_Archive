// src: RTTI (.?AVCPhysMotor@@ in server.dll); str "InputSetTargetSpeed" / "SetSpeed" (datadesc lea at server.dll:0x8a0127);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_motor.h).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <math.h>
#include "source2/server_phys_motor.h"
#include "include/pose_controller_inputs.h"

static inline float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

static inline float CurTime(CGlobalVarsBase* pGlobals) {
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

static inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline void CPhysMotor::CalculateAcceleration() {
    if (m_spinUp != 0.0f)
        m_angularAcceleration = fabsf(m_flSpeed / m_spinUp);
    else
        m_angularAcceleration = fabsf(m_flSpeed);
}

// server.dll:0x8a0340 (266 B, chained: 0x8a0340 + 0x8a0370 + 0x8a0431)
void CPhysMotor::InputSetTargetSpeed(const CEntityInputData& inputdata) {
    if (m_flSpeed == InputToFloat(inputdata))
        return;

    float flSpeed = InputToFloat(inputdata);
    CGlobalVarsBase* pGlobals = gpGlobals;
    m_flSpeed = flSpeed;
    SetNextThink(CurTime(pGlobals), nullptr);
    m_lastTime = CurTime();
    CalculateAcceleration();
}
