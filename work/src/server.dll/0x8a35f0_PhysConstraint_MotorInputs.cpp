// src: str "InputSetMotorTargetVelocity" (CPhysConstraint data description server.dll:0x8a37b0), "InputSetMotorTargetAngle",
//      "InputSetVelocity", "InputSetMinLimit", "InputSetMaxLimit" (CPhysHinge 0x8a62e0), "InputSetOffset",
//      "InputSetVelocity" (CPhysSlideConstraint 0x8a92e0)
#include "../../include/source2/server_phys_slide_constraint.h"
#include "../../include/source2/entity_io.h"
#include "../../include/source2/mathlib/vector_inlines.h"

const float DEGREES_TO_RADIANS = 3.14159265358979323846f / 180.0f; // src: public SDK mathlib DEG2RAD

// guess: name; a joint of the given type between two bodies
inline bool IsJointOfType(const CPhysConstraint* pEntity, int nType)
{
    return pEntity->m_pConstraint && pEntity->m_pConstraint->GetReferenceObject() && pEntity->m_pConstraint->GetAttachedObject()
        && pEntity->m_pConstraint->GetConstraintType() == nType;
}

// guess: name
inline float GetInertia(IPhysConstraintBody* pBody)
{
    const Vector& vInertia = pBody->GetMassProperties().m_vInertia;
    return FastSqrt(vInertia.x * vInertia.x + vInertia.y * vInertia.y + vInertia.z * vInertia.z);
}

// guess: name; the position between the limits for a value of 0 to 1
inline float GetPositionInLimits(const PhysJointLimits_t& limits, float flFraction)
{
    float flPosition = (limits.m_flMax - limits.m_flMin) * flFraction + limits.m_flMin;
    if (flPosition > limits.m_flMax)
        return limits.m_flMax;
    return flPosition < limits.m_flMin ? limits.m_flMin : flPosition;
}

// guess: name
inline IPhysConstraintBody* GetDynamicBody(const CPhysConstraint* pEntity)
{
    IPhysConstraintBody* pBody = pEntity->m_pConstraint->GetReferenceObject();
    if (pBody->GetMotionType() != PHYS_MOTION_DYNAMIC)
        pBody = pEntity->m_pConstraint->GetAttachedObject();
    return pBody;
}

// guess: name
inline void DriveHingeToAngle(IPhysHingeMotor* pMotor, float flAngle, float flFrequency, float flDampingRatio)
{
    pMotor->SetMotorMode(PHYS_MOTOR_POSITION);
    pMotor->SetMotorTargetAngle(flAngle);
    pMotor->SetMotorFrequency(flFrequency);
    pMotor->SetMotorDampingRatio(flDampingRatio);
}

// guess: name
inline void DriveSlideToOffset(IPhysSlideMotor* pMotor, float flOffset, float flFrequency, float flDampingRatio)
{
    pMotor->SetMotorMode(PHYS_MOTOR_POSITION);
    pMotor->SetMotorTargetOffset(flOffset);
    pMotor->SetMotorFrequency(flFrequency);
    pMotor->SetMotorDampingRatio(flDampingRatio);
}

// server.dll:0x8a35f0 (205 B)
void CPhysConstraint::InputSetMotorTargetVelocity(inputdata_t& inputdata)
{
    if (!m_pConstraint)
        return;
    if (m_pConstraint->GetConstraintType() == PHYS_JOINT_HINGE) {
        float flVelocity = InputValueFloat(inputdata.value);
        CPhysHingeMotor motor(m_pConstraint);
        IPhysHingeMotor* pMotor = &motor;
        pMotor->SetMotorTargetVelocity(flVelocity * DEGREES_TO_RADIANS);
    }
    if (m_pConstraint->GetConstraintType() == PHYS_JOINT_SLIDE) {
        float flVelocity = InputValueFloat(inputdata.value);
        CPhysSlideMotor motor(m_pConstraint);
        IPhysSlideMotor* pMotor = &motor;
        pMotor->SetMotorTargetVelocity(flVelocity);
    }
}

// server.dll:0x8a5590 (364 B)
void CPhysHinge::InputSetMotorTargetAngle(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_HINGE))
        return;
    float flFraction = InputValueFloat(inputdata.value);
    CPhysHingeMotor motor(m_pConstraint);
    IPhysHingeMotor* pMotor = &motor;
    PhysJointLimits_t limits;
    pMotor->GetLimits(limits);
    float flAngle = GetPositionInLimits(limits, flFraction);
    float flFrequency = m_flMotorFrequency;
    float flDampingRatio = m_flMotorDampingRatio;
    GetDynamicBody(this);
    DriveHingeToAngle(pMotor, flAngle, flFrequency, flDampingRatio);
}

// server.dll:0x8a5700 (559 B)
void CPhysHinge::InputSetVelocity(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_HINGE))
        return;

    float flInertia = 1.0f;
    int nBodies = 0;
    IPhysConstraintBody* pReference = m_pConstraint->GetReferenceObject();
    IPhysConstraintBody* pAttached = m_pConstraint->GetAttachedObject();
    if (pReference->GetMotionType() == PHYS_MOTION_DYNAMIC) {
        flInertia = GetInertia(pReference);
        nBodies++;
        pReference->GetMass();
    }
    if (pAttached->GetMotionType() == PHYS_MOTION_DYNAMIC) {
        flInertia += GetInertia(pAttached);
        nBodies++;
        pAttached->GetMass();
    }
    if (nBodies)
        flInertia /= nBodies;

    float flLoadScale = m_systemLoadScale;
    if (flLoadScale == 0.0f)
        flLoadScale = 1.0f;
    float flVelocity = InputValueFloat(inputdata.value);
    CPhysHingeMotor motor(m_pConstraint);
    IPhysHingeMotor* pMotor = &motor;
    pMotor->SetMotorTargetVelocity(flVelocity * DEGREES_TO_RADIANS);
    pMotor->SetMotorMaxTorque(fabsf(flVelocity) * flLoadScale * flInertia);
}

// server.dll:0x8a5930 (173 B)
void CPhysHinge::InputSetHingeFriction(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_HINGE))
        return;
    m_hingeFriction = InputValueFloat(inputdata.value);
    m_hinge.hingeAxis.flMotorMaxTorque = m_hingeFriction;
    CPhysHingeMotor motor(m_pConstraint);
    IPhysHingeMotor* pMotor = &motor;
    pMotor->ApplyFriction(m_hingeFriction);
}

// server.dll:0x8a59e0 (223 B)
void CPhysHinge::InputSetMinLimit(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_HINGE))
        return;
    m_flMinRotation = InputValueFloat(inputdata.value);
    CPhysHingeMotor motor(m_pConstraint);
    IPhysHingeMotor* pMotor = &motor;
    if (pMotor->GetConstraint()) {
        PhysJointLimits_t limits;
        pMotor->GetLimits(limits);
        limits.m_flMin = m_flMinRotation;
        pMotor->SetLimits(limits);
    }
}

// server.dll:0x8a5ac0 (223 B)
void CPhysHinge::InputSetMaxLimit(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_HINGE))
        return;
    m_flMaxRotation = InputValueFloat(inputdata.value);
    CPhysHingeMotor motor(m_pConstraint);
    IPhysHingeMotor* pMotor = &motor;
    if (pMotor->GetConstraint()) {
        PhysJointLimits_t limits;
        pMotor->GetLimits(limits);
        limits.m_flMax = m_flMaxRotation;
        pMotor->SetLimits(limits);
    }
}

// server.dll:0x8a8c80 (361 B)
void CPhysSlideConstraint::InputSetOffset(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_SLIDE))
        return;
    float flFraction = InputValueFloat(inputdata.value);
    CPhysSlideMotor motor(m_pConstraint);
    IPhysSlideMotor* pMotor = &motor;
    PhysJointLimits_t limits;
    pMotor->GetLimits(limits);
    float flOffset = GetPositionInLimits(limits, flFraction);
    float flFrequency = m_flMotorFrequency;
    float flDampingRatio = m_flMotorDampingRatio;
    GetDynamicBody(this);
    DriveSlideToOffset(pMotor, flOffset, flFrequency, flDampingRatio);
}

// server.dll:0x8a8df0 (177 B)
void CPhysSlideConstraint::InputSetVelocity(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_SLIDE))
        return;
    float flVelocity = InputValueFloat(inputdata.value);
    CPhysSlideMotor motor(m_pConstraint);
    IPhysSlideMotor* pMotor = &motor;
    pMotor->SetMotorMode(PHYS_MOTOR_VELOCITY);
    pMotor->SetMotorTargetVelocity(flVelocity);
}

// server.dll:0x8a8eb0 (161 B)
void CPhysSlideConstraint::InputSetSlideFriction(inputdata_t& inputdata)
{
    if (!IsJointOfType(this, PHYS_JOINT_SLIDE))
        return;
    m_slideFriction = InputValueFloat(inputdata.value);
    CPhysSlideMotor motor(m_pConstraint);
    IPhysSlideMotor* pMotor = &motor;
    pMotor->ApplyFriction(m_slideFriction);
}
