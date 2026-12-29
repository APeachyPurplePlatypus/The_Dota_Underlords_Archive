// src: RTTI (.?AVCPhysMotor@@ in server.dll);
//      public Source SDK 2013 game/server/physconstraint.cpp (CPhysMotor::Think);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_motor.h).
#include <math.h>
#include "source2/server_phys_motor.h"
#include "source2/server_phys_hinge.h"

static const float DEG_TO_RAD = 0.017453292519943295f; // (float)(M_PI / 180.0), public Source SDK mathlib.h DEG2RAD

static inline float ReadCurrentTime(CGlobalVarsBase* pGlobals) {
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

static inline float ApproachSpeed(float flTarget, float flValue, float flSpeed) {
    float flDelta = flTarget - flValue;
    if (flDelta > flSpeed)
        flValue += flSpeed;
    else if (flDelta < -flSpeed)
        flValue -= flSpeed;
    else
        flValue = flTarget;
    return flValue;
}

// server.dll:0x8a0e70 (422 B, chained: 0x8a0e70 + 0x8a0ea5 + 0x8a0f24)
void CPhysMotor::Think() {
    float flTargetSpeed = m_flSpeed;
    float flSpeed;
    if (m_spinUp > 0.0f) {
        float flAbsSpeed = fabsf(flTargetSpeed);
        float flDt = ReadCurrentTime(gpGlobals) - m_lastTime;
        flSpeed = ApproachSpeed(m_flSpeed, m_motor.m_speed, flDt * (flAbsSpeed / m_spinUp));
    } else {
        flSpeed = flTargetSpeed;
    }
    m_motor.m_speed = flSpeed;

    if (m_pConstraint) {
        CPhysHingeMotor motor(static_cast<IPhysConstraintHandle*>(m_pConstraint));
        IPhysHingeMotor* pMotor = &motor;
        pMotor->SetMotorTargetVelocity(m_motor.m_speed * DEG_TO_RAD);
    }

    m_lastTime = ReadCurrentTime(gpGlobals);
    if (m_motor.m_speed != m_flSpeed) {
        SetNextThink(ReadCurrentTime(gpGlobals), nullptr);
    }
}
