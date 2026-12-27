// src: str "InputTurnOn" / "TurnOn" in CPhysMotor's data description at server.dll:0x8a0135..0x8a0158.
// The input signature follows CPhysMotor::InputSetTargetSpeed.
#include "source2/server_phys_motor.h"
#include "source2/server_phys_hinge.h"

static float ReadCurrentTime(CGlobalVarsBase* pGlobals) {
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

void CPhysMotor::InputTurnOn(const CEntityInputData&) {
    if (m_pConstraint) {
        CPhysHingeMotor motor(static_cast<IPhysConstraintHandle*>(m_pConstraint));
        IPhysHingeMotor* pMotor = &motor;
        pMotor->SetMotorMode(PHYS_MOTOR_VELOCITY);
    }

    m_lastTime = ReadCurrentTime(gpGlobals);
    UpdateUnit(); // CBaseEntity slot 123
}
