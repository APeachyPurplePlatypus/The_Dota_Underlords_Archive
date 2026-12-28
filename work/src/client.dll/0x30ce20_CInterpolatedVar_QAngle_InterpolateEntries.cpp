// The value of an interpolated angle between two entries of the history.
// src: RTTI CInterpolatedVar<QAngle> (client.dll:0xd97990); public Source SDK interpolatedvar.h, lerp_functions.h, mathlib.h
// Bodies: interpolated_var_evaluate.h
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector_compare.h"

// public SDK mathlib/vector.h, there members of QAngle
inline QAngle operator+(const QAngle& a, const QAngle& b) {
    QAngle res;
    res.x = a.x + b.x;
    res.y = a.y + b.y;
    res.z = a.z + b.z;
    return res;
}

inline QAngle operator*(const QAngle& a, float fl) {
    QAngle res;
    res.x = a.x * fl;
    res.y = a.y * fl;
    res.z = a.z * fl;
    return res;
}

#include "source2/interpolated_var_evaluate.h"

void AngleQuaternion(const QAngle& angles, Quaternion& q);                               // src: client.dll:0xad58f0; public SDK mathlib.h
void QuaternionSlerp(const Quaternion& p, const Quaternion& q, float t, Quaternion& qt); // src: client.dll:0xadbeb0; public SDK mathlib.h
void QuaternionAngles(const Quaternion& q, QAngle& angles);                              // src: client.dll:0xadafe0; public SDK mathlib.h

// public SDK mathlib/mathlib.h
template <>
inline QAngle Lerp<QAngle>(float flPercent, const QAngle& q1, const QAngle& q2) {
    // Avoid precision errors
    if (q1 == q2)
        return q1;

    Quaternion src, dest;
    AngleQuaternion(q1, src);
    AngleQuaternion(q2, dest);

    Quaternion result;
    QuaternionSlerp(src, dest, flPercent, result);

    QAngle output;
    QuaternionAngles(result, output);
    return output;
}

typedef CInterpolatedVarArrayBase<QAngle, false, false, CGlobalInterpolationLerpFuncs<QAngle>> CInterpolatedAngles;

template void CInterpolatedAngles::InterpolateEntries(QAngle*, float, const InterpSampleEntry_t*, const InterpSampleEntry_t*); // client.dll:0x30ce20
