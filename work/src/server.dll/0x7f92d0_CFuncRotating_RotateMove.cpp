// src: RTTI CFuncRotating; Source SDK 2013 game/server/bmodels.cpp CFuncRotating::RotateMove (server.dll:0x7f92d0,
//      the SetMoveDone target SetTargetSpeed stores at 0x7f9486). This build measures the remaining angle with
//      AngleDiff (0xb885c0) and also stops when the rotation has passed the start angle (sign of the remaining angle
//      against the sign of m_flSpeed, 0x7f93f1..0x7f940b).
#include <math.h>
#include "../../include/source2/server_func_rotating.h"

float AngleDiff(float destAngle, float srcAngle); // src: server.dll:0xb885c0 (mathlib)

// src: public/mathlib/vector.h (Source SDK 2013): Vector::operator[] / QAngle::operator[] (`((vec_t*)this)[i]`) and
//      QAngle::operator*(float), as free helpers because the shared Vector / QAngle declare no such members yet
inline float VectorComponent(const Vector& v, int i)
{
    return (&v.x)[i];
}

inline float AngleComponent(const QAngle& a, int i)
{
    return (&a.x)[i];
}

inline QAngle AngleScale(const QAngle& a, float fl)
{
    QAngle res;
    res.x = a.x * fl;
    res.y = a.y * fl;
    res.z = a.z * fl;
    return res;
}

// server.dll:0x7f92d0 (365 B)
void CFuncRotating::RotateMove()
{
    SetMoveDoneTime(10);

    if (m_bStopAtStartPos) {
        SetMoveDoneTime(GetNextMoveInterval());
        int checkAxis = 2;

        if (VectorComponent(m_vecMoveAng, 0) != 0) {
            checkAxis = 0;
        } else if (VectorComponent(m_vecMoveAng, 1) != 0) {
            checkAxis = 1;
        }

        float angDelta = AngleDiff(AngleComponent(m_angStart, checkAxis), AngleComponent(GetLocalAngles(), checkAxis));

        QAngle avel = GetLocalAngularVelocity();
        QAngle avelpertick = AngleScale(avel, gpGlobals->m_flTickInterval);

        if (fabsf(angDelta) <= fabsf(AngleComponent(avelpertick, checkAxis)) || (angDelta < 0 && m_flSpeed > 0) || (angDelta > 0 && m_flSpeed < 0)) {
            SetTargetSpeed(0);
            SetLocalAngles(m_angStart);
            m_bStopAtStartPos = false;
        }
    }
}
