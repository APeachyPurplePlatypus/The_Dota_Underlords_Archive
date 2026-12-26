// FUN_790830 (server.dll:0x790830, 459 B): distance from a point to the segment [vecStart, vecEnd],
// negated when the point projects outside the segment. Called from server.dll:0x90d921.
// Area: game | Canonical recipe: 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast.

#include "include/w175_vector_math.h"

// server.dll:0x790830 (459 B)
float FUN_790830(const Vector& vecPoint, const Vector& vecStart, const Vector& vecEnd) {
    Vector vecToPoint;
    VectorSubtract(vecPoint, vecStart, vecToPoint);
    Vector vecDir;
    VectorSubtract(vecEnd, vecStart, vecDir);
    float flLength = VectorNormalize(vecDir);
    float flDot = DotProduct(vecToPoint, vecDir);
    if (flDot < 0.0f)
        return -VectorDistance(vecPoint, vecStart);
    if (flDot > flLength)
        return -VectorDistance(vecPoint, vecEnd);
    Vector vecClosest;
    VectorMA(vecStart, flDot, vecDir, vecClosest);
    return VectorDistance(vecPoint, vecClosest);
}
