// src: RTTI CFuncRotating; Source SDK 2013 game/server/bmodels.cpp: CFuncRotating::SpinUpMove (server.dll:0x7f8f90),
//      SpinDown (expanded in its two callers), SpinDownMove (0x7f90a0), ReverseMove (0x7f91c0). These are the
//      SetMoveDone targets SetTargetSpeed (0x7f9440) stores (lea at 0x7f94ab / 0x7f94bf / 0x7f94cf).
//      SpinDown compares single-precision magnitudes (andps / comiss at 0x7f910a): fabsf there, while the speed
//      arithmetic is the SDK's double-precision text (cvtps2pd / mulsd).
//      SetTargetSpeed is a call in ReverseMove (jmp 0x7f9440), so its body is not part of this file.
#include <math.h>
#include "../../include/source2/server_func_rotating.h"

// src: Source SDK 2013 game/server/baseentity.h
#define SetMoveDone(a) m_pfnMoveDone = static_cast<void (CBaseEntity::*)()>(a)

// server.dll:0x7f8f90 (267 B)
void CFuncRotating::SpinUpMove()
{
    // Calculate our new speed.
    bool bSpinUpDone = false;
    float flNewSpeed = fabs(m_flSpeed) + 0.2 * m_flMaxSpeed * m_flFanFriction;
    if (fabs(flNewSpeed) >= fabs(m_flTargetSpeed)) {
        // Reached our target speed.
        flNewSpeed = m_flTargetSpeed;
        bSpinUpDone = !m_bStopAtStartPos;
    } else if (m_flTargetSpeed < 0) {
        // Spinning up in reverse - negate the speed.
        flNewSpeed *= -1;
    }

    // Apply the new speed, adjust sound pitch and volume.
    UpdateSpeed(flNewSpeed);

    // If we've met or exceeded target speed, stop spinning up.
    if (bSpinUpDone) {
        SetMoveDone(&CFuncRotating::RotateMove);
        RotateMove();
    }

    SetMoveDoneTime(GetNextMoveInterval());
}

// Decelerates the rotator from a higher speed to a lower one; true when the target speed is reached.
inline bool CFuncRotating::SpinDown(float flTargetSpeed)
{
    // Bleed off a little speed due to friction.
    bool bSpinDownDone = false;
    float flNewSpeed = fabs(m_flSpeed) - 0.1 * m_flMaxSpeed * m_flFanFriction;
    if (flNewSpeed < 0) {
        flNewSpeed = 0;
    }

    if (fabsf(flNewSpeed) <= fabsf(flTargetSpeed)) {
        // Reached our target speed.
        flNewSpeed = flTargetSpeed;
        bSpinDownDone = !m_bStopAtStartPos;
    } else if (m_flSpeed < 0) {
        // Spinning down in reverse - negate the speed.
        flNewSpeed *= -1;
    }

    // Apply the new speed, adjust sound pitch and volume.
    UpdateSpeed(flNewSpeed);

    return bSpinDownDone;
}

// server.dll:0x7f90a0 (287 B)
void CFuncRotating::SpinDownMove()
{
    // If we've met or exceeded target speed, stop spinning down.
    if (SpinDown(m_flTargetSpeed)) {
        SetMoveDone(&CFuncRotating::RotateMove);
        RotateMove();
    } else {
        SetMoveDoneTime(GetNextMoveInterval());
    }
}

// server.dll:0x7f91c0 (261 B)
void CFuncRotating::ReverseMove()
{
    if (SpinDown(0)) {
        // We've reached zero - spin back up to the target speed.
        SetTargetSpeed(m_flTargetSpeed);
    } else {
        SetMoveDoneTime(GetNextMoveInterval());
    }
}

