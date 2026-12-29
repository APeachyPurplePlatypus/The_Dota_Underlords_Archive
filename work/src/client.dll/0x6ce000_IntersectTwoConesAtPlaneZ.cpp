// src: guess - IntersectTwoConesAtPlaneZ (client.dll:0x6ce000, 629 B)
// Intersects two vertical cones with apexes vA/vB and half-angles flAngleA/flAngleB at plane z = flZ,
// returning the circle-circle intersection point with the larger 2D signed cross product (vA - p) x (vB - p).
#include <math.h>
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector.h"
#include "source2/mathlib/vector_inlines.h"

bool IntersectTwoConesAtPlaneZ(float flZ, const Vector& vA, float flAngleA, const Vector& vB, float flAngleB, Vector* pOut) {
    Vector vCenterA(vA.x, vA.y, flZ);
    Vector vCenterB(vB.x, vB.y, flZ);
    float flRadiusA = (vA.z - flZ) / tanf(flAngleA);
    float flRadiusB = (vB.z - flZ) / tanf(flAngleB);

    Vector vDiff = vCenterB - vCenterA;
    float flSumR = fabsf(flRadiusA) + fabsf(flRadiusB);
    float flDistSq = vDiff.Length2DSqr();
    if (flDistSq > flSumR * flSumR)
        return false;

    float flDist = vDiff.Length2D();
    float flCosTheta = (flDist * flDist - flRadiusB * flRadiusB + flRadiusA * flRadiusA) / (2.0f * flDist) / flRadiusA;
    if (fabsf(flCosTheta) > 1.0f)
        return false;

    float flTheta = acosf(flCosTheta);
    float flBaseAngle = atan2f(vDiff.y, vDiff.x);
    float flAngle1 = flBaseAngle + flTheta;
    float flAngle2 = flBaseAngle - flTheta;

    Vector vP1(vCenterA.x + cosf(flAngle1) * flRadiusA, vCenterA.y + sinf(flAngle1) * flRadiusA, flZ);
    Vector vP2(vCenterA.x + cosf(flAngle2) * flRadiusA, vCenterA.y + sinf(flAngle2) * flRadiusA, flZ);

    float flCross1 = (vCenterA - vP1).Cross(vCenterB - vP1).z;
    float flCross2 = (vCenterA - vP2).Cross(vCenterB - vP2).z;
    *pOut = (flCross1 >= flCross2) ? vP1 : vP2;
    return true;
}
