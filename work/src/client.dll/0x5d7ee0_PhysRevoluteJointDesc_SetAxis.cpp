#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/phys_revolute_joint.h"
#include "source2/mathlib/joint_rotation.h"
#include "source2/mathlib/vector_inlines.h"
#include <float.h>

static Quaternion RotationFromUp(Vector axis) {
    VectorNormalize(axis);
    const Vector up(0.0f, 0.0f, 1.0f);
    const Vector axisSum = up + axis;
    constexpr float half = 0.5f;
    constexpr float minLengthSquared = 1000.0f * FLT_MIN;
    if (axisSum.LengthSqr() * (half * half) > minLengthSquared) {
        return Quaternion(-axisSum.y * half, axisSum.x * half, 0.0f, axisSum.z * half);
    }

    return Quaternion(0.0f, 1.0f, 0.0f, 0.0f);
}

static Quaternion InverseBodyRotation(const IPhysicsJointBody& body) {
    Quaternion inverse;
    QuaternionConjugate(body.GetOrientation(), inverse);
    return inverse;
}

// src: guess - client.dll:0x5dcf19 sets the two revolute joint frames from a world-space hinge axis.
void PhysRevoluteJointDesc_t::SetAxis(const Vector& vecAxis) {
    const Quaternion world = QuaternionNormalizeCopy(RotationFromUp(vecAxis));
    m_Frames[0].m_qRotation = ComposeJointRotation(InverseBodyRotation(*m_pBodies[0]), world);
    m_Frames[1].m_qRotation = ComposeJointRotation(InverseBodyRotation(*m_pBodies[1]), world);
}
