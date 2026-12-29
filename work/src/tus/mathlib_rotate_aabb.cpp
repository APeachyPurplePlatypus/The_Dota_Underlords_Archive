// Source 2 mathlib RotateAABB.
// src: public/mathlib/mathlib.h, mathlib/mathlib_base.cpp RotateAABB;
//      server.dll:0xb8e380 / client.dll:0xadc4a0 (507 B x 2 = 1,014 B).
// Canonical recipe: mathlib (14.29.30148 --profile valve -- /fp:fast /Iwork/include).

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include <math.h>

// src: public/mathlib/mathlib.h (inline)
inline float DotProduct(const Vector& a, const float* b) {
    return a.x * b[0] + a.y * b[1] + a.z * b[2];
}

// src: public/mathlib/mathlib.h (inline)
inline float DotProductAbs(const Vector& v0, const float* v1) {
    return fabsf(v0.x * v1[0]) + fabsf(v0.y * v1[1]) + fabsf(v0.z * v1[2]);
}

// Rotates an axis-aligned bounding box by the 3x3 rotation of a matrix and returns the axis-aligned bounds.
void RotateAABB(const matrix3x4_t& transform, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut,
                Vector& vecMaxsOut) { // src: server.dll:0xb8e380, client.dll:0xadc4a0 (507 B)
    Vector localCenter;
    VectorAdd(vecMinsIn, vecMaxsIn, localCenter);
    localCenter.x *= 0.5f;
    localCenter.y *= 0.5f;
    localCenter.z *= 0.5f;

    Vector localExtents;
    VectorSubtract(vecMaxsIn, localCenter, localExtents);

    float flCenterX = DotProduct(localCenter, transform[0]);
    float flCenterY = DotProduct(localCenter, transform[1]);
    float flCenterZ = DotProduct(localCenter, transform[2]);
    Vector newCenter = { flCenterX, flCenterY, flCenterZ };

    Vector newExtents;
    newExtents.x = DotProductAbs(localExtents, transform[0]);
    newExtents.y = DotProductAbs(localExtents, transform[1]);
    newExtents.z = DotProductAbs(localExtents, transform[2]);

    VectorSubtract(newCenter, newExtents, vecMinsOut);
    VectorAdd(newCenter, newExtents, vecMaxsOut);
}
