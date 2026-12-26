// src: Source 2 mathlib/collisionutils.cpp - IsSphereIntersectingCone (server.dll:0xb95660)
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

bool IsSphereIntersectingCone(
    const Vector& vecSphereCenter,
    float flSphereRadius,
    const Vector& vecConeOrigin,
    const Vector& vecConeNormal,
    float flSine,
    float flCosine)
{
    Vector vecBackOrigin = vecConeOrigin - vecConeNormal * (flSphereRadius / flSine);
    Vector vecDelta = vecSphereCenter - vecBackOrigin;
    float flDot = DotProduct(vecDelta, vecConeNormal);
    if (flDot >= vecDelta.Length() * flCosine) {
        vecDelta = vecSphereCenter - vecConeOrigin;
        flDot = -DotProduct(vecDelta, vecConeNormal);
        float flDist = vecDelta.Length();
        if (flDot >= flDist * flSine) {
            return (flDist <= flSphereRadius);
        }
        return true;
    }
    return false;
}
